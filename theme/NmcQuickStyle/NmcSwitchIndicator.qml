// SPDX-FileCopyrightText: 2026 T-Systems International
// SPDX-License-Identifier: GPL-2.0-or-later

import QtQuick
import Style

Rectangle {
    id: root

    required property bool controlEnabled
    required property bool pressed
    required property bool hovered
    required property bool visualFocus
    required property bool checked
    required property real visualPosition

    implicitWidth: NmcStyle.switchWidth
    implicitHeight: NmcStyle.switchHeight

    radius: height / 2
    color: NmcStyle.switchTrack(root.checked, root.controlEnabled, root.pressed, root.hovered)
    antialiasing: true

    Rectangle {
        width: NmcStyle.switchThumbSize
        height: width
        radius: width / 2

        x: NmcStyle.switchThumbInset + root.visualPosition * Math.max(0, parent.width - width - 2 * NmcStyle.switchThumbInset)
        y: (parent.height - height) / 2

        color: NmcStyle.switchThumb(root.checked, root.controlEnabled)
        antialiasing: true

        Behavior on x {
            enabled: !root.pressed
            SmoothedAnimation { velocity: 200 }
        }
    }

    Rectangle {
        anchors.fill: parent
        anchors.margins: -NmcStyle.selectionIndicatorInset
        radius: height / 2
        color: "transparent"
        border.width: NmcStyle.thickBorderWidth
        border.color: NmcStyle.focus
        visible: root.controlEnabled && root.visualFocus
        antialiasing: true
    }
}
