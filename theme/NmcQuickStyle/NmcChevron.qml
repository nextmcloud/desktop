// SPDX-FileCopyrightText: 2026 T-Systems International
// SPDX-License-Identifier: GPL-2.0-or-later

import QtQuick
import QtQuick.Shapes
import Style

Item {
    id: root

    property color color: NmcStyle.text
    property int direction: Qt.DownArrow

    implicitWidth: NmcStyle.fieldArrowSize
    implicitHeight: NmcStyle.fieldArrowSize

    Shape {
        anchors.fill: parent
        rotation: root.direction === Qt.UpArrow ? 180 : root.direction === Qt.LeftArrow ? 90 : root.direction === Qt.RightArrow ? -90 : 0

        ShapePath {
            strokeColor: root.color
            strokeWidth: NmcStyle.thickBorderWidth
            fillColor: "transparent"
            capStyle: ShapePath.RoundCap
            joinStyle: ShapePath.RoundJoin
            startX: root.width * 0.22
            startY: root.height * 0.35
            PathLine { x: root.width * 0.5; y: root.height * 0.65 }
            PathLine { x: root.width * 0.78; y: root.height * 0.35 }
        }
    }
}
