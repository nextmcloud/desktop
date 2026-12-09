// SPDX-FileCopyrightText: 2026 T-Systems International
// SPDX-License-Identifier: GPL-2.0-or-later

pragma Singleton

import QtQuick
import com.nextcloud.desktopclient

QtObject {
    readonly property bool darkMode: Theme.darkMode

    // ODS token sources
    readonly property var colors: Theme.odsColors
    readonly property var metrics: Theme.odsMetrics
    readonly property var typography: Theme.odsTypography

    // Native application typography
    readonly property string fontFamily: Theme.odsFontFamily
    readonly property bool customFontAvailable: Theme.odsFontAvailable

    // Token access
    function color(token, fallback) {
        const value = colors ? colors[token] : undefined;
        return value !== undefined && value !== null ? value : fallback;
    }

    function metric(token, fallback) {
        const value = metrics ? metrics[token] : undefined;
        return typeof value === "number" && value >= 0 ? value : fallback;
    }

    function fontSize(role, fallback) {
        const value = typography ? typography[role] : undefined;
        return value && value.pixelSize > 0 ? value.pixelSize : fallback;
    }

    function fontWeight(role, fallback) {
        const value = typography ? typography[role] : undefined;
        return value && value.fontWeight > 0 ? value.fontWeight : fallback;
    }

    function fontForRole(role) {
        return Qt.font({
            family: fontFamily,
            pixelSize: fontSize(role, bodyMediumFontPixelSize),
            weight: fontWeight(role, regularFontWeight)
        });
    }

    // Basic colors
    readonly property color accent: color("coloursBasicAccent", Theme.wizardHeaderBackgroundColor)
    readonly property color accentSecondary: color("coloursBasicAccentSecondary", darkMode ? "#ffffff" : "#000000")
    readonly property color textOnAccent: color("coloursBasicTextOnAccent", "#ffffff")
    readonly property color textOnAccentSecondary: color("coloursBasicTextOnAccentSecondary", darkMode ? "#000000" : "#ffffff")
    readonly property color background: color("coloursBasicBackground", darkMode ? "#000000" : "#ffffff")
    readonly property color backgroundSubtle: color("coloursBasicBackgroundSubtle", darkMode ? "#202020" : "#f1f1f1")
    readonly property color backgroundCard: color("coloursBasicBackgroundCard", backgroundSubtle)
    readonly property color backgroundCardSubtle: color("coloursBasicBackgroundCardSubtle", background)
    readonly property color text: color("coloursBasicText", darkMode ? "#ffffff" : "#000000")
    readonly property color textDominant: color("coloursBasicTextDominant", accent)
    readonly property color textRecessive: color("coloursBasicTextRecessive", darkMode ? "#dddddd" : "#414141")
    readonly property color textLink: color("coloursBasicTextLink", accent)
    readonly property color stroke: color("coloursBasicStroke", text)
    readonly property color strokeSubtle: color("coloursBasicStrokeSubtle", darkMode ? "#cacaca" : "#828282")
    readonly property color modalOverlay: color("coloursBasicModalOverlay", Qt.rgba(0, 0, 0, 0.4))

    // Accent shades
    readonly property color accentSubtle: color("coloursShadesAccentsAccentSubtle", backgroundSubtle)
    readonly property color textOnAccentSubtle: color("coloursShadesAccentsTextOnAccentSubtle", text)
    readonly property color accentSecondarySubtle: color("coloursShadesAccentsAccentSecondarySubtle", backgroundSubtle)
    readonly property color accentSecondaryMedium: color("coloursShadesAccentsAccentSecondaryMedium", backgroundSubtle)
    readonly property color accentSecondaryStrong: color("coloursShadesAccentsAccentSecondaryStrong", accentSecondary)

    // Hover states
    readonly property color accentHover: color("coloursInteractionStatesHoverAccentHover", accent)
    readonly property color accentSubtleHover: color("coloursInteractionStatesHoverAccentSubtleHover", accentSubtle)
    readonly property color accentSecondaryHover: color("coloursInteractionStatesHoverAccentSecondaryHover", accentSecondary)
    readonly property color backgroundHover: color("coloursInteractionStatesHoverBackgroundHover", backgroundSubtle)
    readonly property color backgroundSubtleHover: color("coloursInteractionStatesHoverBackgroundSubtleHover", backgroundHover)
    readonly property color strokeHover: color("coloursInteractionStatesHoverStrokeHover", stroke)
    readonly property color strokeSubtleHover: color("coloursInteractionStatesHoverStrokeSubtleHover", strokeHover)
    readonly property color textHover: color("coloursInteractionStatesHoverTextHover", text)
    readonly property color textLinkHover: color("coloursInteractionStatesHoverTextLinkHover", textLink)

    // Pressed states
    readonly property color accentPressed: color("coloursInteractionStatesPressedAccentPressed", accent)
    readonly property color accentSubtlePressed: color("coloursInteractionStatesPressedAccentSubtlePressed", accentSubtle)
    readonly property color accentSecondaryPressed: color("coloursInteractionStatesPressedAccentSecondaryPressed", accentSecondary)
    readonly property color backgroundPressed: color("coloursInteractionStatesPressedBackgroundPressed", backgroundSubtle)
    readonly property color backgroundSubtlePressed: color("coloursInteractionStatesPressedBackgroundSubtlePressed", backgroundPressed)
    readonly property color strokePressed: color("coloursInteractionStatesPressedStrokePressed", stroke)
    readonly property color textPressed: color("coloursInteractionStatesPressedTextPressed", text)
    readonly property color textLinkPressed: color("coloursInteractionStatesPressedTextLinkPressed", textLink)

    // Disabled states
    readonly property color disabledText: color("coloursInteractionStatesDisabledTextDisabled", textRecessive)
    readonly property color disabledTextOnAccent: color("coloursInteractionStatesDisabledTextOnAccentDisabled", disabledText)
    readonly property color disabledBackground: color("coloursInteractionStatesDisabledBackgroundDisabled", backgroundSubtle)
    readonly property color disabledBackgroundCard: color("coloursInteractionStatesDisabledBackgroundCardDisabled", disabledBackground)
    readonly property color disabledStroke: color("coloursInteractionStatesDisabledStrokeDisabled", strokeSubtle)
    readonly property color disabledAccent: color("coloursInteractionStatesDisabledAccentDisabled", disabledBackground)

    // Focus states
    readonly property color focus: color("coloursInteractionStatesFocusFocus", stroke)
    readonly property color focusStrokeActive: color("coloursInteractionStatesFocusStrokeActive", strokeSubtle)

    // Functional colors
    readonly property color error: color("coloursFunctionalDestructiveStandard", "#c20d00")
    readonly property color errorHover: color("coloursFunctionalDestructiveHovered", error)
    readonly property color errorPressed: color("coloursFunctionalDestructivePressed", error)
    readonly property color errorSubtle: color("coloursFunctionalDestructiveSubtle", backgroundSubtle)
    readonly property color warning: color("coloursFunctionalWarningStandard", "#993300")
    readonly property color warningHover: color("coloursFunctionalWarningHovered", warning)
    readonly property color warningPressed: color("coloursFunctionalWarningPressed", warning)
    readonly property color warningSubtle: color("coloursFunctionalWarningSubtle", backgroundSubtle)
    readonly property color success: color("coloursFunctionalSuccessStandard", "#007845")
    readonly property color successHover: color("coloursFunctionalSuccessHovered", success)
    readonly property color successPressed: color("coloursFunctionalSuccessPressed", success)
    readonly property color successSubtle: color("coloursFunctionalSuccessSubtle", backgroundSubtle)
    readonly property color info: color("coloursFunctionalInformationalStandard", "#2238df")
    readonly property color infoHover: color("coloursFunctionalInformationalHovered", info)
    readonly property color infoPressed: color("coloursFunctionalInformationalPressed", info)
    readonly property color infoSubtle: color("coloursFunctionalInformationalSubtle", backgroundSubtle)
    readonly property color notification: color("coloursFunctionalNotificationNotification", error)
    readonly property color textOnNotification: color("coloursFunctionalNotificationTextOnNotification", "#ffffff")

    // Semantic component colors
    readonly property color fieldBackground: background
    readonly property color fieldBorder: strokeSubtle
    readonly property color rowBackground: backgroundCard
    readonly property color rowBorder: strokeSubtle
    readonly property color rowDisabledBackground: disabledBackgroundCard
    readonly property color rowDisabledBorder: disabledStroke
    readonly property color selectedBackground: accentSubtle
    readonly property color selectedBorder: accent
    readonly property color selectedText: textOnAccentSubtle

    // Semantic button colors
    readonly property color primaryButtonBackground: accent
    readonly property color primaryButtonHover: accentHover
    readonly property color primaryButtonPressed: accentPressed
    readonly property color primaryButtonText: textOnAccent
    readonly property color secondaryButtonBackground: backgroundSubtle
    readonly property color secondaryButtonHover: backgroundSubtleHover
    readonly property color secondaryButtonPressed: backgroundSubtlePressed
    readonly property color secondaryButtonBorder: strokeSubtle
    readonly property color secondaryButtonText: text
    readonly property color disabledButtonBackground: disabledBackground
    readonly property color disabledButtonBorder: disabledStroke
    readonly property color disabledButtonText: disabledText

    // Border widths
    readonly property int normalBorderWidth: metric("strokes1", 1)
    readonly property int thickBorderWidth: metric("strokes2", 2)
    readonly property int extraThickBorderWidth: metric("strokes3", 4)

    // Border radii
    readonly property int radiusZero: metric("radiusZero", 0)
    readonly property int radiusExtraSmall: metric("radiusExtraSmall", 6)
    readonly property int radiusSmall: metric("radiusSmall", 8)
    readonly property int radiusMedium: metric("radiusMedium", 16)
    readonly property int radiusLarge: metric("radiusLarge", 24)
    readonly property int radiusExtraLarge: metric("radiusExtraLarge", 32)
    readonly property int radiusExtraExtraLarge: metric("radiusExtraExtraLarge", 48)
    readonly property int radiusFull: metric("radiusFull", 999)

    // Spacing
    readonly property int spacingNone: metric("spacingComponent0", 0)
    readonly property int spacingExtraSmall: metric("spacingComponent1", 2)
    readonly property int spacingSmall: metric("spacingComponent2", 4)
    readonly property int spacingMedium: metric("spacingComponent3", 8)
    readonly property int spacingStandard: metric("spacingComponent4", 12)
    readonly property int spacingLarge: metric("spacingComponent5", 16)
    readonly property int spacingExtraLarge: metric("spacingComponent6", 20)
    readonly property int spacingSection: metric("spacingComponent7", 24)
    readonly property int spacingLargeSection: metric("spacingComponent8", 32)
    readonly property int spacingExtraLargeSection: metric("spacingComponent9", 40)
    readonly property int spacingMaximum: metric("spacingComponent10", 48)

    // Icon sizes
    readonly property int extraSmallIconSize: metric("sizingComponent4", 8)
    readonly property int smallIconSize: metric("sizingComponent7", 16)
    readonly property int mediumIconSize: metric("sizingComponent10", 24)
    readonly property int largeIconSize: metric("sizingComponent12", 32)

    // Desktop component sizes
    readonly property int compactControlHeight: metric("sizingComponent8", 20)
    readonly property int smallControlHeight: metric("sizingComponent10", 24)
    readonly property int mediumControlHeight: metric("sizingComponent12", 32)
    readonly property int standardControlHeight: metric("sizingComponent13", 40)
    readonly property int largeControlHeight: metric("sizingComponent14", 48)
    readonly property int scrollBarWidth: metric("sizingComponent6", 12)
    readonly property int progressBarHeight: metric("sizingComponent4", 8)

    // Button geometry
    readonly property int pillButtonRadius: radiusFull
    readonly property int buttonMinimumHeight: standardControlHeight
    readonly property int iconButtonSize: standardControlHeight
    readonly property int buttonHorizontalPadding: spacingExtraLarge
    readonly property int buttonVerticalPadding: spacingMedium

    function buttonRadius(width, height) {
        return Math.max(0, Math.min(pillButtonRadius, width / 2, height / 2));
    }

    // Button appearance
    function buttonBackground(variant, enabled, pressed, hovered) {
        if (!enabled) {
            if (variant === "primary")
                return disabledAccent;
            if (variant === "destructive")
                return disabledBackground;
            return "transparent";
        }

        switch (variant) {
        case "primary":
            return pressed ? accentPressed : hovered ? accentHover : accent;
        case "destructive":
            return pressed ? errorPressed : hovered ? errorHover : error;
        case "tertiary":
            return pressed ? backgroundSubtlePressed : hovered ? backgroundSubtleHover : "transparent";
        case "secondary":
        default:
            return pressed ? backgroundPressed : hovered ? backgroundHover : "transparent";
        }
    }

    function buttonBorder(variant, enabled, pressed, hovered) {
        if (variant !== "secondary")
            return "transparent";
        if (!enabled)
            return disabledStroke;
        if (pressed)
            return strokePressed;
        return hovered ? strokeHover : stroke;
    }

    function buttonText(variant, enabled, pressed, hovered) {
        if (!enabled)
            return variant === "primary" ? disabledTextOnAccent : disabledText;

        switch (variant) {
        case "primary":
            return textOnAccent;
        case "destructive":
            return "#ffffff";
        case "tertiary":
            return pressed ? textPressed : hovered ? textHover : text;
        case "secondary":
        default:
            return text;
        }
    }

    // Input field geometry
    readonly property int fieldMinimumWidth: metric("sizingComponent20", 160)
    readonly property int fieldMinimumHeight: standardControlHeight
    readonly property int textAreaMinimumHeight: metric("sizingComponent18", 88)
    readonly property int fieldRadius: radiusSmall
    readonly property int fieldHorizontalPadding: spacingStandard
    readonly property int fieldVerticalPadding: spacingMedium

    readonly property int fieldArrowAreaWidth: metric("sizingComponent12", 32)
    readonly property int fieldArrowSize: smallIconSize
    readonly property int fieldArrowRadius: radiusExtraSmall
    readonly property int spinBoxMinimumWidth: metric("sizingComponent17", 80)
    readonly property int comboBoxPopupSpacing: spacingSmall

    function fieldArrowBackground(enabled, pressed, hovered) {
        if (!enabled)
            return "transparent";
        return pressed ? backgroundPressed : hovered ? backgroundHover : "transparent";
    }

    // Input field appearance
    function inputBackground(enabled) {
        return enabled ? fieldBackground : disabledBackground;
    }

    function inputBorder(enabled, focused, hovered) {
        if (!enabled)
            return disabledStroke;
        if (focused)
            return focusStrokeActive;
        return hovered ? strokeSubtleHover : fieldBorder;
    }

    function inputText(enabled) {
        return enabled ? text : disabledText;
    }

    function inputPlaceholder(enabled) {
        return enabled ? textRecessive : disabledText;
    }

    // Selection control geometry
    readonly property int selectionIndicatorSize: compactControlHeight
    readonly property int selectionIndicatorInset: spacingExtraSmall
    readonly property int selectionControlPadding: spacingSmall
    readonly property int selectionControlSpacing: spacingMedium
    readonly property int selectionCheckMarkSize: metric("sizingComponent6", 12)
    readonly property int selectionRadioDotSize: metric("sizingComponent5", 10)

    // Selection control appearance
    function selectionAccent(enabled, pressed, hovered) {
        if (!enabled)
            return disabledAccent;
        return pressed ? accentPressed : hovered ? accentHover : accent;
    }

    function selectionBackground(enabled, pressed, hovered) {
        if (!enabled)
            return disabledBackground;
        return pressed ? backgroundSubtlePressed : hovered ? backgroundSubtleHover : backgroundSubtle;
    }

    function selectionBorder(enabled, focused, hovered) {
        if (!enabled)
            return disabledStroke;
        if (focused)
            return focus;
        return hovered ? strokeSubtleHover : strokeSubtle;
    }

    function selectionText(enabled) {
        return enabled ? text : disabledText;
    }

    function selectionMark(enabled) {
        return enabled ? textOnAccent : disabledTextOnAccent;
    }

    // Switch geometry
    readonly property int switchWidth: mediumControlHeight
    readonly property int switchHeight: compactControlHeight
    readonly property int switchThumbSize: smallIconSize
    readonly property int switchThumbInset: spacingExtraSmall

    // Switch appearance
    function switchTrack(checked, enabled, pressed, hovered) {
        if (!enabled)
            return checked ? disabledAccent : disabledBackground;
        if (checked)
            return selectionAccent(enabled, pressed, hovered);
        return pressed ? stroke : hovered ? textRecessive : strokeSubtle;
    }

    function switchThumb(checked, enabled) {
        if (!enabled)
            return disabledTextOnAccent;
        return checked ? textOnAccent : background;
    }

    // Menu geometry
    readonly property int menuRadius: radiusSmall
    readonly property int menuItemRadius: radiusExtraSmall
    readonly property int menuPadding: spacingSmall
    readonly property int menuItemMinimumHeight: standardControlHeight
    readonly property int menuItemHorizontalPadding: spacingStandard
    readonly property int menuItemVerticalPadding: spacingMedium
    readonly property int menuMinimumWidth: fieldMinimumWidth

    // Menu appearance
    readonly property color menuBackground: background
    readonly property color menuBorder: strokeSubtle
    readonly property color menuSeparator: strokeSubtle

    function menuItemBackground(enabled, pressed, highlighted, hovered) {
        if (!enabled)
            return "transparent";
        if (pressed)
            return accentSubtlePressed;
        if (highlighted)
            return accentSubtle;
        return hovered ? backgroundHover : "transparent";
    }

    function menuItemText(enabled, pressed, highlighted) {
        if (!enabled)
            return disabledText;
        return pressed || highlighted ? textOnAccentSubtle : text;
    }

    // Scroll control geometry
    readonly property int scrollBarHandleWidth: extraSmallIconSize
    readonly property int scrollBarPadding: spacingExtraSmall
    readonly property int scrollIndicatorHandleWidth: metric("sizingComponent3", 4)
    readonly property int scrollIndicatorWidth: scrollIndicatorHandleWidth + 2 * scrollBarPadding

    // Scroll control appearance
    readonly property color scrollBarHandle: strokeSubtle
    readonly property color scrollBarHandleHover: textRecessive
    readonly property color scrollBarHandlePressed: text
    readonly property color scrollBarHandleDisabled: disabledStroke
    readonly property int scrollBarFadeDelay: 450
    readonly property int scrollBarFadeDuration: 200

    // Progress bar geometry
    readonly property int progressBarMinimumWidth: fieldMinimumWidth

    // Progress bar appearance
    readonly property color progressBarBackground: disabledBackground
    readonly property color progressBarForeground: accent
    readonly property color progressBarDisabledForeground: disabledAccent

    // Tooltip geometry
    readonly property int toolTipRadius: radiusExtraSmall
    readonly property int toolTipHorizontalPadding: spacingStandard
    readonly property int toolTipVerticalPadding: spacingMedium
    readonly property int toolTipOffset: spacingSmall
    readonly property int toolTipMargins: spacingMedium

    // Tooltip appearance
    readonly property color toolTipBackground: text
    readonly property color toolTipText: background

    // Typography sizes
    readonly property int microcopyFontPixelSize: fontSize("microcopy-regular", 12)
    readonly property int bodySmallFontPixelSize: fontSize("body-s-regular", 14)
    readonly property int bodyMediumFontPixelSize: fontSize("body-m-regular", 16)
    readonly property int bodyLargeFontPixelSize: fontSize("body-l", 20)
    readonly property int paragraphFontPixelSize: fontSize("paragraph", 20)
    readonly property int subtitleFontPixelSize: fontSize("subtitle", 22)
    readonly property int titleSmallFontPixelSize: fontSize("title-s", 24)
    readonly property int titleMediumFontPixelSize: fontSize("title-m", 28)
    readonly property int titleLargeFontPixelSize: fontSize("title-l", 32)
    readonly property int titleExtraLargeFontPixelSize: fontSize("title-xl", 48)
    readonly property int displayFontPixelSize: fontSize("display", 72)

    // Typography weights
    readonly property int regularFontWeight: fontWeight("body-m-regular", Font.Medium)
    readonly property int boldFontWeight: fontWeight("body-m-bold", Font.Bold)

    // Delegate appearance
    function delegateBackground(enabled, pressed, highlighted, hovered) {
        if (!enabled)
            return "transparent";
        if (pressed)
            return accentSubtlePressed;
        if (highlighted)
            return accentSubtle;
        if (hovered)
            return backgroundHover;
        return "transparent";
    }

    function delegateText(enabled, pressed, highlighted) {
        if (!enabled)
            return disabledText;
        return pressed || highlighted ? textOnAccentSubtle : text;
    }
}
