// SPDX-FileCopyrightText: 2026 T-Systems International
// SPDX-License-Identifier: GPL-2.0-or-later

import QtQuick
import QtQuick.Shapes
import Style

Item {
    id: root

    required property bool controlEnabled
    required property bool pressed
    required property bool hovered
    required property bool visualFocus
    required property int checkState

    readonly property bool selected: checkState !== Qt.Unchecked
    readonly property color indicatorColor: selected ? NmcStyle.selectionAccent(controlEnabled, pressed, hovered) : NmcStyle.selectionBackground(controlEnabled, pressed, hovered)
    readonly property color markColor: NmcStyle.selectionMark(controlEnabled)

    implicitWidth: NmcStyle.selectionIndicatorSize
    implicitHeight: NmcStyle.selectionIndicatorSize

    Rectangle {
        anchors.fill: parent
        anchors.margins: NmcStyle.selectionIndicatorInset
        radius: Math.min(NmcStyle.radiusExtraSmall, width / 4)
        color: root.indicatorColor
        border.width: NmcStyle.normalBorderWidth
        border.color: root.selected ? root.indicatorColor : NmcStyle.selectionBorder(root.controlEnabled, root.visualFocus, root.hovered)
        antialiasing: true

        Shape {
            anchors.centerIn: parent
            width: NmcStyle.selectionCheckMarkSize
            height: NmcStyle.selectionCheckMarkSize
            visible: root.checkState === Qt.Checked

            ShapePath {
                strokeColor: root.markColor
                strokeWidth: NmcStyle.thickBorderWidth
                fillColor: "transparent"
                capStyle: ShapePath.RoundCap
                joinStyle: ShapePath.RoundJoin
                startX: 1
                startY: 6

                PathLine { x: 4; y: 9 }
                PathLine { x: 11; y: 2 }
            }
        }

        Rectangle {
            anchors.centerIn: parent
            width: NmcStyle.selectionCheckMarkSize
            height: NmcStyle.thickBorderWidth
            radius: height / 2
            color: root.markColor
            visible: root.checkState === Qt.PartiallyChecked
        }
    }

    Rectangle {
        anchors.fill: parent
        radius: NmcStyle.radiusExtraSmall
        color: "transparent"
        border.width: NmcStyle.thickBorderWidth
        border.color: NmcStyle.focus
        visible: root.controlEnabled && root.visualFocus
    }
}
