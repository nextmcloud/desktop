// SPDX-FileCopyrightText: 2026 T-Systems International
// SPDX-License-Identifier: GPL-2.0-or-later

import QtQuick
import QtQuick.Controls.impl
import QtQuick.Templates as T
import Style

T.ToolButton {
    id: control

    readonly property string variant:
        highlighted ? "primary" : "secondary"

    readonly property bool active:
        down || checked

    readonly property bool iconOnly:
        text.length === 0
        || display === T.AbstractButton.IconOnly

    readonly property color foregroundColor:
        NmcStyle.buttonText(
            variant,
            enabled,
            active,
            hovered
        )

    implicitWidth: Math.max(
        implicitBackgroundWidth + leftInset + rightInset,
        implicitContentWidth + leftPadding + rightPadding,
        iconOnly ? implicitHeight : 0
    )

    implicitHeight: Math.max(
        implicitBackgroundHeight + topInset + bottomInset,
        implicitContentHeight + topPadding + bottomPadding
    )

    padding: NmcStyle.buttonVerticalPadding
    topPadding: NmcStyle.buttonVerticalPadding + (iconOnly ? 0 : 1)
    bottomPadding: Math.max(0, NmcStyle.buttonVerticalPadding - (iconOnly ? 0 : 1))
    spacing: NmcStyle.spacingMedium

    hoverEnabled: true

    font: NmcStyle.fontForRole("body-m-regular")

    icon.width: NmcStyle.mediumIconSize
    icon.height: NmcStyle.mediumIconSize

    contentItem: IconLabel {
        spacing: control.spacing
        mirrored: control.mirrored
        display: control.display

        icon: control.icon
        defaultIconColor: control.foregroundColor

        text: control.text
        font: control.font
        color: control.foregroundColor

        alignment: Qt.AlignCenter
    }

    background: Rectangle {
        implicitWidth: NmcStyle.iconButtonSize
        implicitHeight: NmcStyle.iconButtonSize

        radius: NmcStyle.buttonRadius(width, height)

        color: NmcStyle.buttonBackground(
            control.variant,
            control.enabled,
            control.active,
            control.hovered
        )

        border.width: control.variant === "primary"
            ? 0
            : NmcStyle.normalBorderWidth

        border.color: NmcStyle.buttonBorder(
            control.variant,
            control.enabled,
            control.active,
            control.hovered
        )

        Rectangle {
            anchors.fill: parent
            anchors.margins: NmcStyle.thickBorderWidth

            visible: control.enabled && control.visualFocus
            color: "transparent"

            radius: NmcStyle.buttonRadius(width, height)

            border.width: NmcStyle.thickBorderWidth
            border.color: NmcStyle.focus
        }
    }
}
