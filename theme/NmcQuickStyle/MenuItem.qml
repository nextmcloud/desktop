// SPDX-FileCopyrightText: 2026 T-Systems International
// SPDX-License-Identifier: GPL-2.0-or-later

import QtQuick
import QtQuick.Controls.impl
import QtQuick.Templates as T
import Style

T.MenuItem {
    id: control

    readonly property color foregroundColor: NmcStyle.menuItemText(enabled, down, highlighted)

    implicitWidth: Math.max(implicitBackgroundWidth + leftInset + rightInset, implicitContentWidth + leftPadding + rightPadding)
    implicitHeight: Math.max(implicitBackgroundHeight + topInset + bottomInset, implicitContentHeight + topPadding + bottomPadding, implicitIndicatorHeight + topPadding + bottomPadding)

    padding: NmcStyle.menuPadding
    leftPadding: NmcStyle.menuItemHorizontalPadding
    rightPadding: NmcStyle.menuItemHorizontalPadding
    topPadding: NmcStyle.menuItemVerticalPadding + 1
    bottomPadding: Math.max(0, NmcStyle.menuItemVerticalPadding - 1)

    spacing: NmcStyle.spacingMedium
    hoverEnabled: true

    font: NmcStyle.fontForRole("body-m-regular")

    icon.width: NmcStyle.smallIconSize
    icon.height: NmcStyle.smallIconSize

    contentItem: IconLabel {
        readonly property real arrowPadding: control.subMenu && control.arrow ? control.arrow.width + control.spacing : 0
        readonly property real indicatorPadding: control.checkable && control.indicator ? control.indicator.width + control.spacing : 0

        leftPadding: !control.mirrored ? indicatorPadding : arrowPadding
        rightPadding: control.mirrored ? indicatorPadding : arrowPadding

        spacing: control.spacing
        mirrored: control.mirrored
        display: control.display
        alignment: Qt.AlignLeft | Qt.AlignVCenter

        icon: control.icon
        defaultIconColor: control.foregroundColor
        text: control.text
        font: control.font
        color: control.foregroundColor
    }

    indicator: ColorImage {
        width: NmcStyle.smallIconSize
        height: NmcStyle.smallIconSize

        x: control.mirrored ? control.width - width - control.rightPadding : control.leftPadding
        y: control.topPadding + (control.availableHeight - height) / 2

        visible: control.checked
        source: control.checkable ? "qrc:/qt-project.org/imports/QtQuick/Controls/Basic/images/check.png" : ""

        color: control.foregroundColor
        defaultColor: "#353637"
    }

    arrow: ColorImage {
        width: NmcStyle.smallIconSize
        height: NmcStyle.smallIconSize

        x: control.mirrored ? control.leftPadding : control.width - width - control.rightPadding
        y: control.topPadding + (control.availableHeight - height) / 2

        visible: !!control.subMenu
        mirror: control.mirrored
        source: control.subMenu ? "qrc:/qt-project.org/imports/QtQuick/Controls/Basic/images/arrow-indicator.png" : ""

        color: control.foregroundColor
        defaultColor: "#353637"
    }

    background: Rectangle {
        implicitWidth: NmcStyle.menuMinimumWidth
        implicitHeight: NmcStyle.menuItemMinimumHeight

        radius: NmcStyle.menuItemRadius

        color: NmcStyle.menuItemBackground(control.enabled, control.down, control.highlighted, control.hovered)

        // qmllint disable missing-property
        border.width: control.enabled && (control.visualFocus || (Qt.styleHints.accessibility.contrastPreference === Qt.HighContrast && control.highlighted)) ? NmcStyle.normalBorderWidth : 0
        // qmllint enable missing-property
        border.color: NmcStyle.focus
    }
}
