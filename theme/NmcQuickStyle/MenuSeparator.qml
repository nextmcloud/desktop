// SPDX-FileCopyrightText: 2026 T-Systems International
// SPDX-License-Identifier: GPL-2.0-or-later

import QtQuick
import QtQuick.Templates as T
import Style

T.MenuSeparator {
    id: control

    implicitWidth: Math.max(implicitBackgroundWidth + leftInset + rightInset, implicitContentWidth + leftPadding + rightPadding)
    implicitHeight: Math.max(implicitBackgroundHeight + topInset + bottomInset, implicitContentHeight + topPadding + bottomPadding)

    horizontalPadding: NmcStyle.menuItemHorizontalPadding
    verticalPadding: NmcStyle.spacingSmall

    contentItem: Rectangle {
        implicitWidth: NmcStyle.menuMinimumWidth - 2 * control.horizontalPadding
        // qmllint disable missing-property
        implicitHeight: Qt.styleHints.accessibility.contrastPreference === Qt.HighContrast ? NmcStyle.thickBorderWidth : NmcStyle.normalBorderWidth
        // qmllint enable missing-property

        color: NmcStyle.menuSeparator
    }
}
