// SPDX-FileCopyrightText: 2026 T-Systems International
// SPDX-License-Identifier: GPL-2.0-or-later

import QtQuick
import QtQuick.Templates as T
import Style

T.ScrollIndicator {
    id: control

    implicitWidth: Math.max(implicitBackgroundWidth + leftInset + rightInset, implicitContentWidth + leftPadding + rightPadding)
    implicitHeight: Math.max(implicitBackgroundHeight + topInset + bottomInset, implicitContentHeight + topPadding + bottomPadding)

    padding: NmcStyle.scrollBarPadding

    contentItem: Rectangle {
        implicitWidth: NmcStyle.scrollIndicatorHandleWidth
        implicitHeight: NmcStyle.scrollIndicatorHandleWidth

        radius: Math.min(width, height) / 2

        // qmllint disable missing-property
        color: Qt.styleHints.accessibility.contrastPreference === Qt.HighContrast ? NmcStyle.text : NmcStyle.scrollBarHandle
        // qmllint enable missing-property

        visible: control.size < 1.0
        opacity: 0

        states: State {
            name: "active"
            when: control.active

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
