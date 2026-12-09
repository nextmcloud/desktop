// SPDX-FileCopyrightText: 2026 T-Systems International
// SPDX-License-Identifier: GPL-2.0-or-later

import QtQuick
import QtQuick.Templates as T
import Style

T.SwitchDelegate {
    id: control

    implicitWidth: Math.max(implicitBackgroundWidth + leftInset + rightInset, implicitContentWidth + leftPadding + rightPadding, implicitIndicatorWidth + leftPadding + rightPadding)
    implicitHeight: Math.max(implicitBackgroundHeight + topInset + bottomInset, implicitContentHeight + topPadding + bottomPadding, implicitIndicatorHeight + topPadding + bottomPadding)

    horizontalPadding: NmcStyle.spacingStandard
    verticalPadding: NmcStyle.spacingMedium
    spacing: NmcStyle.selectionControlSpacing
    hoverEnabled: true
    font: NmcStyle.fontForRole("body-m-regular")
    icon.width: NmcStyle.mediumIconSize
    icon.height: NmcStyle.mediumIconSize

    indicator: NmcSwitchIndicator {
        x: control.text.length > 0 || control.icon.name.length > 0 || control.icon.source.toString().length > 0 ? (control.mirrored ? control.leftPadding : control.width - width - control.rightPadding) : control.leftPadding + (control.availableWidth - width) / 2
        y: control.topPadding + (control.availableHeight - height) / 2
        controlEnabled: control.enabled
        pressed: control.down
        hovered: control.hovered
        visualFocus: control.visualFocus
        checked: control.checked
        visualPosition: control.visualPosition
    }

    contentItem: NmcDelegateContent {
        control: control
    }

    background: NmcDelegateBackground {
        control: control
    }
}
