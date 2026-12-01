// SPDX-FileCopyrightText: 2026 T-Systems International
// SPDX-License-Identifier: GPL-2.0-or-later

#include "nmcdesigntokens.h"

#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLoggingCategory>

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
