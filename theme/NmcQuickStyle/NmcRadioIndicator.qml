// SPDX-FileCopyrightText: 2026 T-Systems International
// SPDX-License-Identifier: GPL-2.0-or-later

import QtQuick
import Style

Item {
    id: root

    required property bool controlEnabled
    required property bool pressed
    required property bool hovered
    required property bool visualFocus
    required property bool checked

    readonly property color indicatorAccent: NmcStyle.selectionAccent(controlEnabled, pressed, hovered)

    implicitWidth: NmcStyle.selectionIndicatorSize
    implicitHeight: NmcStyle.selectionIndicatorSize

    Rectangle {
        anchors.fill: parent
        anchors.margins: NmcStyle.selectionIndicatorInset
        radius: width / 2
        color: NmcStyle.selectionBackground(root.controlEnabled, root.pressed, root.hovered)
        border.width: NmcStyle.thickBorderWidth
        border.color: root.checked ? root.indicatorAccent : NmcStyle.selectionBorder(root.controlEnabled, root.visualFocus, root.hovered)
        antialiasing: true

        Rectangle {
            anchors.centerIn: parent
            width: NmcStyle.selectionRadioDotSize
            height: width
            radius: width / 2
            color: root.indicatorAccent
            visible: root.checked
            antialiasing: true
        }
    }

    Rectangle {
        anchors.fill: parent
        radius: width / 2
        color: "transparent"
        border.width: NmcStyle.thickBorderWidth
        border.color: NmcStyle.focus
        visible: root.controlEnabled && root.visualFocus
        antialiasing: true
    }
}
