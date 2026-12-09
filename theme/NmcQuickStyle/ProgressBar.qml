// SPDX-FileCopyrightText: 2026 T-Systems International
// SPDX-License-Identifier: GPL-2.0-or-later

import QtQuick
import QtQuick.Templates as T
import Style

T.ProgressBar {
    id: control

    implicitWidth: Math.max(implicitBackgroundWidth + leftInset + rightInset, implicitContentWidth + leftPadding + rightPadding)
    implicitHeight: Math.max(implicitBackgroundHeight + topInset + bottomInset, implicitContentHeight + topPadding + bottomPadding)

    padding: 0

    readonly property color foregroundColor: enabled ? NmcStyle.progressBarForeground : NmcStyle.progressBarDisabledForeground

    contentItem: Item {
        implicitWidth: NmcStyle.progressBarMinimumWidth
        implicitHeight: NmcStyle.progressBarHeight

        Item {
            id: track

            width: parent.width
            height: Math.min(parent.height, NmcStyle.progressBarHeight)
            anchors.verticalCenter: parent.verticalCenter

            clip: true

            // Determinate progress.
            Rectangle {
                visible: !control.indeterminate && control.position > 0

                width: track.width * control.position
                height: track.height

                x: control.mirrored ? track.width - width : 0

                radius: Math.min(width, height) / 2
                color: control.foregroundColor
            }

            // Indeterminate progress.
            Rectangle {
                id: busyIndicator

                visible: control.indeterminate

                property real phase: 0

                width: track.width * 0.3
                height: track.height

                x: control.mirrored ? track.width - phase * (track.width + width) : -width + phase * (track.width + width)

                radius: Math.min(width, height) / 2
                color: control.foregroundColor

                NumberAnimation on phase {
                    from: 0
                    to: 1
                    duration: 1200
                    loops: Animation.Infinite
                    running: control.visible && control.indeterminate
                }
            }
        }
    }

    background: Rectangle {
        implicitWidth: NmcStyle.progressBarMinimumWidth
        implicitHeight: NmcStyle.progressBarHeight

        height: Math.min(control.height, NmcStyle.progressBarHeight)
        y: (control.height - height) / 2

        radius: Math.min(width, height) / 2
        color: NmcStyle.progressBarBackground
    }
}
