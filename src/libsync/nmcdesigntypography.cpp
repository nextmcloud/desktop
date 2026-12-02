
// SPDX-FileCopyrightText: 2026 T-Systems International
// SPDX-License-Identifier: GPL-2.0-or-later

#include "nmcdesigntypography.h"
#include "nmcdesigntokens.h"

#include <QApplication>
#include <QFile>
#include <QFontDatabase>
#include <QFontInfo>
#include <QLoggingCategory>
#include <QStringList>

namespace OCC
{

Q_LOGGING_CATEGORY(lcNmcDesignTypography, "nextcloud.nmc.designtypography", QtInfoMsg)

namespace
{

struct FontState {
    bool initialized = false;
    bool available = false;

    QString family;

    int uprightFontId = -1;
    int italicFontId = -1;
};

FontState &fontState()
{
    static FontState state;

    return state;
}

const QString uprightResource = QStringLiteral(":/nmc/ods/fonts/TeleNeoVariable-Upright.ttf");

const QString italicResource = QStringLiteral(":/nmc/ods/fonts/TeleNeoVariable-Italic.ttf");

void releaseFonts(FontState &state)
{
    if (state.uprightFontId >= 0) {
        QFontDatabase::removeApplicationFont(state.uprightFontId);

        state.uprightFontId = -1;
    }

    if (state.italicFontId >= 0) {
        QFontDatabase::removeApplicationFont(state.italicFontId);

        state.italicFontId = -1;
    }

    state.family.clear();
    state.available = false;
}

} // namespace

bool NmcDesignTypography::initialize()
{
    auto &state = fontState();

    if (state.initialized) {
        return state.available;
    }

    if (!QApplication::instance()) {
        qCWarning(lcNmcDesignTypography) << "Cannot initialize typography before QApplication";

        return false;
    }

    state.initialized = true;

    if (!QFile::exists(uprightResource) || !QFile::exists(italicResource)) {
        qCInfo(lcNmcDesignTypography) << "TeleNeo font resources unavailable,"
                                         "using system font";

        return false;
    }

    state.uprightFontId = QFontDatabase::addApplicationFont(uprightResource);

    state.italicFontId = QFontDatabase::addApplicationFont(italicResource);

    if (state.uprightFontId < 0 || state.italicFontId < 0) {
        qCWarning(lcNmcDesignTypography) << "Failed to register TeleNeo fonts";

        releaseFonts(state);

        return false;
    }

    const auto uprightFamilies = QFontDatabase::applicationFontFamilies(state.uprightFontId);

    const auto italicFamilies = QFontDatabase::applicationFontFamilies(state.italicFontId);

    qCInfo(lcNmcDesignTypography) << "TeleNeo upright font families:" << uprightFamilies;

    qCInfo(lcNmcDesignTypography) << "TeleNeo italic font families:" << italicFamilies;

    // Both font files should provide the same family.
    for (const auto &family : uprightFamilies) {
        if (italicFamilies.contains(family)) {
            state.family = family;
            break;
        }
    }

    if (state.family.isEmpty()) {
        qCWarning(lcNmcDesignTypography) << "No common TeleNeo font family found";

        releaseFonts(state);

        return false;
    }

    state.available = true;

    qCInfo(lcNmcDesignTypography) << "Initialized ODS typography"
                                  << "family:" << state.family;

    return true;
}

bool NmcDesignTypography::isAvailable()
{
    return fontState().available;
}

QString NmcDesignTypography::fontFamily()
{
    const auto &state = fontState();

    if (state.available) {
        return state.family;
    }

    if (QApplication::instance()) {
        return QApplication::font().family();
    }

    return {};
}

void NmcDesignTypography::applyApplicationFont()
{
    if (!initialize()) {
        return;
    }

    // Use the ODS body typography as the
    // default font for the desktop application.
    auto applicationFont = font(QStringLiteral("body-m-regular"), QApplication::font());

    // Preserve compatibility with upstream code that derives
    // relative font sizes using QFont::pointSize().
    const QFontInfo pixelFontInfo(applicationFont);
    const auto pointSize = pixelFontInfo.pointSizeF();

    if (pointSize > 0) {
        applicationFont.setPointSizeF(pointSize);
    } else {
        qCWarning(lcNmcDesignTypography) << "Unable to resolve ODS application font point size";

        return;
    }

    QApplication::setFont(applicationFont);

    const QFontInfo resolvedFont(QApplication::font());

    qCInfo(lcNmcDesignTypography) << "Applied ODS application font"
                                  << "role:" << "body-m-regular"
                                  << "requested family:" << applicationFont.family() << "resolved family:" << resolvedFont.family()
                                  << "requested point size:" << applicationFont.pointSizeF() << "resolved point size:" << resolvedFont.pointSizeF()
                                  << "resolved pixel size:" << resolvedFont.pixelSize() << "requested weight:" << applicationFont.weight()
                                  << "resolved weight:" << resolvedFont.weight() << "exact match:" << resolvedFont.exactMatch();
}

QFont NmcDesignTypography::font(const QString &role, const QFont &fallback)
{
    auto result = fallback;

    if (initialize()) {
        result.setFamily(fontFamily());
        result.setStyleName(QString());
    }

    const auto typography = NmcDesignTokens::typography(role);

    if (typography.isEmpty()) {
        return result;
    }

    const auto pixelSize = typography.value(QStringLiteral("pixelSize")).toInt();

    const auto weight = typography.value(QStringLiteral("fontWeight")).toInt();

    if (pixelSize > 0) {
        result.setPixelSize(pixelSize);
    }

    if (weight >= 1 && weight <= 1000) {
        result.setWeight(static_cast<QFont::Weight>(weight));
    }

    return result;
}

} // namespace OCC
