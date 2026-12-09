// SPDX-FileCopyrightText: 2026 T-Systems International
// SPDX-License-Identifier: GPL-2.0-or-later

#include "nmcdesignpalette.h"
#include "nmcdesigntokens.h"

#include <QLoggingCategory>

namespace OCC
{

Q_LOGGING_CATEGORY(lcNmcDesignPalette, "nextcloud.nmc.designpalette", QtInfoMsg)

QPalette NmcDesignPalette::create(const QPalette &basePalette, bool darkMode)
{
    if (!NmcDesignTokens::isValid()) {
        qCWarning(lcNmcDesignPalette) << "ODS tokens invalid, using base palette";

        return basePalette;
    }

    QPalette palette = basePalette;

    const auto setColor = [&](QPalette::ColorRole role, const QString &token) {
        const auto color = NmcDesignTokens::color(token, darkMode);

        if (color.isValid()) {
            palette.setColor(role, color);
        }
    };

    const auto setDisabledColor = [&](QPalette::ColorRole role, const QString &token) {
        const auto color = NmcDesignTokens::color(token, darkMode);

        if (color.isValid()) {
            palette.setColor(QPalette::Disabled, role, color);
        }
    };

    // Backgrounds
    setColor(QPalette::Window, QStringLiteral("coloursBasicBackground"));
    setColor(QPalette::Base, QStringLiteral("coloursBasicBackground"));
    setColor(QPalette::AlternateBase, QStringLiteral("coloursBasicBackgroundSubtle"));
    setColor(QPalette::Button, QStringLiteral("coloursBasicBackgroundSubtle"));

    // Text
    setColor(QPalette::WindowText, QStringLiteral("coloursBasicText"));
    setColor(QPalette::Text, QStringLiteral("coloursBasicText"));
    setColor(QPalette::ButtonText, QStringLiteral("coloursBasicText"));
    setColor(QPalette::PlaceholderText, QStringLiteral("coloursBasicTextRecessive"));

    // Tooltips use inverse surface colors.
    setColor(QPalette::ToolTipBase, QStringLiteral("coloursBasicText"));
    setColor(QPalette::ToolTipText, QStringLiteral("coloursBasicBackground"));

    // Accent and selection
    setColor(QPalette::Highlight, QStringLiteral("coloursBasicAccent"));
    setColor(QPalette::HighlightedText, QStringLiteral("coloursBasicTextOnAccent"));
    setColor(QPalette::Accent, QStringLiteral("coloursBasicAccent"));

    // Links
    setColor(QPalette::Link, QStringLiteral("coloursBasicTextLink"));

    setColor(QPalette::LinkVisited, QStringLiteral("coloursBasicTextLink"));

    // Surfaces and borders
    setColor(QPalette::Light, QStringLiteral("coloursBasicBackgroundCard"));
    setColor(QPalette::Mid, QStringLiteral("coloursBasicStrokeSubtle"));

    // Disabled controls
    setDisabledColor(QPalette::Text, QStringLiteral("coloursInteractionStatesDisabledTextDisabled"));
    setDisabledColor(QPalette::WindowText, QStringLiteral("coloursInteractionStatesDisabledTextDisabled"));
    setDisabledColor(QPalette::ButtonText, QStringLiteral("coloursInteractionStatesDisabledTextDisabled"));
    setDisabledColor(QPalette::Button, QStringLiteral("coloursInteractionStatesDisabledBackgroundDisabled"));
    setDisabledColor(QPalette::Highlight, QStringLiteral("coloursInteractionStatesDisabledAccentDisabled"));
    setDisabledColor(QPalette::HighlightedText, QStringLiteral("coloursInteractionStatesDisabledTextDisabled"));
    setDisabledColor(QPalette::Accent, QStringLiteral("coloursInteractionStatesDisabledAccentDisabled"));
    setDisabledColor(QPalette::Base, QStringLiteral("coloursInteractionStatesDisabledBackgroundDisabled"));
    setDisabledColor(QPalette::PlaceholderText, QStringLiteral("coloursInteractionStatesDisabledTextDisabled"));

    qCInfo(lcNmcDesignPalette) << "Created ODS palette"
                               << "darkMode:" << darkMode << "window:" << palette.color(QPalette::Window) << "highlight:" << palette.color(QPalette::Highlight);

    return palette;
}

} // namespace OCC
