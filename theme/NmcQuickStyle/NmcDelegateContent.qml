// SPDX-FileCopyrightText: 2026 T-Systems International
// SPDX-License-Identifier: GPL-2.0-or-later

import QtQuick
import QtQuick.Controls.impl
import QtQuick.Templates as T
import Style

IconLabel {
    id: root

    required property T.ItemDelegate control
    readonly property bool hasLabel: control.text.length > 0 || control.icon.name.length > 0 || control.icon.source.toString().length > 0
    readonly property real indicatorSpace: control.indicator && hasLabel ? control.indicator.width + control.spacing : 0

    leftPadding: control.mirrored ? indicatorSpace : 0
    rightPadding: !control.mirrored ? indicatorSpace : 0
    spacing: control.spacing
    mirrored: control.mirrored
    display: control.display
    alignment: control.display === IconLabel.IconOnly || control.display === IconLabel.TextUnderIcon ? Qt.AlignCenter : Qt.AlignLeft

    icon: control.icon
    defaultIconColor: NmcStyle.delegateText(control.enabled, control.down, control.highlighted)
    text: control.text
    font: control.font
    color: NmcStyle.delegateText(control.enabled, control.down, control.highlighted)
}
