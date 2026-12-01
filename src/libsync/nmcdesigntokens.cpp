// SPDX-FileCopyrightText: 2026 T-Systems International
// SPDX-License-Identifier: GPL-2.0-or-later

#include "nmcdesigntokens.h"

#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLoggingCategory>
#include <QRegularExpression>
#include <QtMath>

namespace OCC
{

Q_LOGGING_CATEGORY(lcNmcDesignTokens, "nextcloud.nmc.designtokens", QtInfoMsg)

namespace
{

QVariantMap loadTokens(const QString &resourcePath, bool colorTokens)
{
    QFile file(resourcePath);

    if (!file.open(QIODevice::ReadOnly)) {
        qCWarning(lcNmcDesignTokens) << "Unable to open ODS resource:" << resourcePath;

        return {};
    }

    QJsonParseError error;
    const auto document = QJsonDocument::fromJson(file.readAll(), &error);

    if (error.error != QJsonParseError::NoError || !document.isObject()) {
        qCWarning(lcNmcDesignTokens) << "Invalid ODS resource:" << resourcePath << error.errorString();

        return {};
    }

    QVariantMap result;
    const auto object = document.object();

    for (auto it = object.constBegin(); it != object.constEnd(); ++it) {
        if (colorTokens) {
            const QColor color(it.value().toString());

            if (!it.value().isString() || !color.isValid()) {
                qCWarning(lcNmcDesignTokens) << "Invalid ODS color token:" << it.key();

                return {};
            }

            result.insert(it.key(), QVariant::fromValue(color));
        } else {
            if (!it.value().isDouble() || it.value().toDouble() < 0) {
                qCWarning(lcNmcDesignTokens) << "Invalid ODS metric token:" << it.key();

                return {};
            }

            result.insert(it.key(), it.value().toDouble());
        }
    }

    qCInfo(lcNmcDesignTokens) << "Loaded" << result.size() << "ODS design tokens from" << resourcePath;

    return result;
}

}

constexpr qreal desktopRootFontSize = 16.0;

int parseFontPixelSize(const QString &value)
{
    static const QRegularExpression remPattern(QStringLiteral(R"(^(\d+(?:\.\d+)?)rem$)"));

    static const QRegularExpression clampPattern(QStringLiteral(R"(^clamp\(\s*(\d+(?:\.\d+)?)rem\s*,[^,]+,\s*(\d+(?:\.\d+)?)rem\s*\)$)"));

    auto match = remPattern.match(value.trimmed());

    if (match.hasMatch()) {
        const auto size = match.captured(1).toDouble();

        return size > 0 ? qRound(size * desktopRootFontSize) : -1;
    }

    match = clampPattern.match(value.trimmed());

    if (match.hasMatch()) {
        const auto minimum = match.captured(1).toDouble();
        const auto maximum = match.captured(2).toDouble();

        if (minimum <= 0 || maximum < minimum) {
            return -1;
        }

        // Desktop applications use the lower bound of
        // responsive ODS typography sizes.
        return qRound(minimum * desktopRootFontSize);
    }

    return -1;
}

QVariantMap loadTypography(const QString &resourcePath)
{
    QFile file(resourcePath);

    if (!file.open(QIODevice::ReadOnly)) {
        qCWarning(lcNmcDesignTokens) << "Unable to open ODS typography resource:" << resourcePath;

        return {};
    }

    QJsonParseError error;
    const auto document = QJsonDocument::fromJson(file.readAll(), &error);

    if (error.error != QJsonParseError::NoError || !document.isObject()) {
        qCWarning(lcNmcDesignTokens) << "Invalid ODS typography resource:" << resourcePath << error.errorString();

        return {};
    }

    QVariantMap result;
    const auto object = document.object();

    for (auto it = object.constBegin(); it != object.constEnd(); ++it) {
        if (!it.value().isObject()) {
            qCWarning(lcNmcDesignTokens) << "Invalid ODS typography role:" << it.key();

            return {};
        }

        const auto role = it.value().toObject();

        const auto fontFamily = role.value(QStringLiteral("fontFamily"));

        const auto fontSize = role.value(QStringLiteral("fontSize"));

        const auto fontWeight = role.value(QStringLiteral("fontWeight"));

        const auto lineHeight = role.value(QStringLiteral("lineHeight"));

        const auto letterSpacing = role.value(QStringLiteral("letterSpacing"));

        const auto textDecoration = role.value(QStringLiteral("textDecoration"));

        const auto pixelSize = parseFontPixelSize(fontSize.toString());

        const auto weight = fontWeight.toDouble();
        const auto height = lineHeight.toDouble();

        if (!fontFamily.isString() || fontFamily.toString().isEmpty() || !fontSize.isString() || pixelSize <= 0 || !fontWeight.isDouble() || weight < 1
            || weight > 1000 || weight != qRound(weight) || !lineHeight.isDouble() || height <= 0 || !letterSpacing.isString() || !textDecoration.isString()) {
            qCWarning(lcNmcDesignTokens) << "Invalid ODS typography token:" << it.key();

            return {};
        }

        auto typography = role.toVariantMap();

        // Add a desktop-compatible size while preserving
        // the original ODS typography values.
        typography.insert(QStringLiteral("pixelSize"), pixelSize);

        typography.insert(QStringLiteral("fontWeight"), qRound(weight));

        result.insert(it.key(), typography);
    }

    qCInfo(lcNmcDesignTokens) << "Loaded" << result.size() << "ODS typography roles from" << resourcePath;

    return result;
}

const QVariantMap &NmcDesignTokens::colors(bool darkMode)
{
    static const auto light = loadTokens(QStringLiteral(":/nmc/ods/light.json"), true);

    static const auto dark = loadTokens(QStringLiteral(":/nmc/ods/dark.json"), true);

    return darkMode ? dark : light;
}

const QVariantMap &NmcDesignTokens::metrics()
{
    static const auto foundation = loadTokens(QStringLiteral(":/nmc/ods/foundation.json"), false);

    return foundation;
}

QColor NmcDesignTokens::color(const QString &token, bool darkMode)
{
    const auto &palette = colors(darkMode);
    const auto it = palette.constFind(token);

    if (it == palette.constEnd()) {
        qCWarning(lcNmcDesignTokens) << "Unknown ODS color token:" << token;

        return {};
    }

    return it.value().value<QColor>();
}

qreal NmcDesignTokens::metric(const QString &token)
{
    const auto &foundation = metrics();
    const auto it = foundation.constFind(token);

    if (it == foundation.constEnd()) {
        qCWarning(lcNmcDesignTokens) << "Unknown ODS metric token:" << token;

        return -1.0;
    }

    return it.value().toReal();
}

const QVariantMap &NmcDesignTokens::typography()
{
    static const auto tokens = loadTypography(QStringLiteral(":/nmc/ods/typography.json"));

    return tokens;
}

QVariantMap NmcDesignTokens::typography(const QString &role)
{
    const auto &tokens = typography();
    const auto it = tokens.constFind(role);

    if (it == tokens.constEnd()) {
        qCWarning(lcNmcDesignTokens) << "Unknown ODS typography role:" << role;

        return {};
    }

    return it.value().toMap();
}

bool NmcDesignTokens::isTypographyValid()
{
    const auto &tokens = typography();

    return !tokens.isEmpty() && tokens.contains(QStringLiteral("body-s-regular")) && tokens.contains(QStringLiteral("body-s-bold"))
        && tokens.contains(QStringLiteral("body-m-regular")) && tokens.contains(QStringLiteral("body-m-bold"))
        && tokens.contains(QStringLiteral("microcopy-regular")) && tokens.contains(QStringLiteral("microcopy-bold"))
        && tokens.contains(QStringLiteral("subtitle"));
}

bool NmcDesignTokens::isValid()
{
    const auto &light = colors(false);
    const auto &dark = colors(true);
    const auto &foundation = metrics();

    if (light.isEmpty() || dark.isEmpty() || foundation.isEmpty() || light.keys() != dark.keys()) {
        return false;
    }

    return light.contains(QStringLiteral("coloursBasicAccent")) && light.contains(QStringLiteral("coloursBasicBackground"))
        && light.contains(QStringLiteral("coloursBasicText")) && light.contains(QStringLiteral("coloursBasicTextOnAccent"))
        && foundation.contains(QStringLiteral("radiusSmall")) && foundation.contains(QStringLiteral("spacingComponent5"))
        && foundation.contains(QStringLiteral("sizingComponent13"));
}

}
