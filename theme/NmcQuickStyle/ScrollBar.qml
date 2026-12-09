// SPDX-FileCopyrightText: 2026 T-Systems International
// SPDX-License-Identifier: GPL-2.0-or-later

import QtQuick
import QtQuick.Templates as T
import Style

T.ScrollBar {
    id: control

    implicitWidth: Math.max(implicitBackgroundWidth + leftInset + rightInset, implicitContentWidth + leftPadding + rightPadding)
    implicitHeight: Math.max(implicitBackgroundHeight + topInset + bottomInset, implicitContentHeight + topPadding + bottomPadding)

    padding: NmcStyle.scrollBarPadding
    hoverEnabled: true

    visible: policy !== T.ScrollBar.AlwaysOff

    minimumSize: orientation === Qt.Horizontal ? Math.min(1, height / Math.max(1, width)) : Math.min(1, width / Math.max(1, height))

    contentItem: Rectangle {
        implicitWidth: NmcStyle.scrollBarHandleWidth
        implicitHeight: NmcStyle.scrollBarHandleWidth

        radius: Math.min(width, height) / 2

        color: {
            if (!control.enabled)
                return NmcStyle.scrollBarHandleDisabled;

            if (control.pressed)
                return NmcStyle.scrollBarHandlePressed;

            if (control.hovered)
                return NmcStyle.scrollBarHandleHover;

            // qmllint disable missing-property
            if (Qt.styleHints.accessibility.contrastPreference === Qt.HighContrast)
                return NmcStyle.text;
            // qmllint enable missing-property

            return NmcStyle.scrollBarHandle;
        }

        opacity: 0

        states: State {
            name: "active"
            when: control.size < 1.0 && (control.policy === T.ScrollBar.AlwaysOn || control.active || control.hovered || control.pressed)

            PropertyChanges {
                control.contentItem.opacity: 1.0
            }
        }

        transitions: Transition {
            from: "active"

            SequentialAnimation {
                PauseAnimation {
                    duration: NmcStyle.scrollBarFadeDelay
                }

                NumberAnimation {
                    target: control.contentItem
                    property: "opacity"
                    duration: NmcStyle.scrollBarFadeDuration
                    to: 0
                }
            }
        }

        visible: control.size < 1.0
    }

    background: Rectangle {
        // qmllint disable missing-property
        visible: Qt.styleHints.accessibility.contrastPreference === Qt.HighContrast
        // qmllint enable missing-property

        opacity: control.contentItem.opacity
        radius: Math.min(width, height) / 2
        color: NmcStyle.backgroundSubtle
    }
}
