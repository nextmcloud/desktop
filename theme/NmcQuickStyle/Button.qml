// SPDX-FileCopyrightText: 2026 T-Systems International
// SPDX-License-Identifier: GPL-2.0-or-later

import QtQuick
import QtQuick.Templates as T
import QtQuick.Controls.impl
import Style

T.Button {
    id: control

    readonly property bool primary: highlighted
    readonly property bool active: down || checked

    readonly property bool iconOnly:
        text.length === 0
        || display === T.AbstractButton.IconOnly

    readonly property string variant:
    highlighted ? "primary" : flat ? "tertiary" : "secondary"

    readonly property color foregroundColor:
        NmcStyle.buttonText(
            variant,
            enabled,
            active,
            hovered
        )

    readonly property color backgroundColor:
        NmcStyle.buttonBackground(
            variant,
            enabled,
            active,
            hovered
        )

    readonly property color borderColor:
        NmcStyle.buttonBorder(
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

    leftPadding: iconOnly
        ? NmcStyle.metric("spacingComponent3", 8)
        : NmcStyle.metric("spacingComponent6", 20)

    rightPadding: leftPadding

    topPadding: NmcStyle.buttonVerticalPadding + (iconOnly ? 0 : 1)
    bottomPadding: Math.max(0, NmcStyle.buttonVerticalPadding - (iconOnly ? 0 : 1))

    spacing: NmcStyle.metric("spacingComponent3", 8)

    hoverEnabled: true

    font: NmcStyle.fontForRole("body-m-regular")

    icon.width: NmcStyle.metric("sizingComponent10", 24)
    icon.height: NmcStyle.metric("sizingComponent10", 24)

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
        implicitWidth: NmcStyle.metric(
            "sizingComponent13", 40)

        implicitHeight: NmcStyle.metric(
            "sizingComponent13", 40)

        radius: Math.max(
            0,
            Math.min(
                NmcStyle.metric("radiusFull", 999),
                width / 2,
                height / 2
            )
        )

        color: control.backgroundColor

        border.width: control.primary || control.flat
            ? 0
            : NmcStyle.metric("strokes1", 1)

        border.color: control.borderColor

        Rectangle {
            anchors.fill: parent

            anchors.margins:
                NmcStyle.metric("strokes2", 2)

            visible: control.enabled && control.visualFocus

            color: "transparent"

            radius: Math.max(
                0,
                Math.min(width, height) / 2
            )

            border.width:
                NmcStyle.metric("strokes2", 2)

            border.color: NmcStyle.color(
                "coloursInteractionStatesFocusFocus",
                control.palette.highlight
            )
        }
    }
}
