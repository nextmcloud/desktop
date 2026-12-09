// SPDX-FileCopyrightText: 2026 T-Systems International
// SPDX-License-Identifier: GPL-2.0-or-later

import QtQuick
import QtQuick.Templates as T
import Style

Rectangle {
    id: root

    required property T.ItemDelegate control

    implicitWidth: NmcStyle.mediumControlHeight
    implicitHeight: NmcStyle.standardControlHeight
    radius: NmcStyle.radiusSmall
    color: NmcStyle.delegateBackground(control.enabled, control.down, control.highlighted, control.hovered)
    border.width: control.enabled && control.visualFocus ? NmcStyle.thickBorderWidth : 0
    border.color: NmcStyle.focus
    antialiasing: true
}
