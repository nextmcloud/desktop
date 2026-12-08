// SPDX-FileCopyrightText: 2026 T-Systems International
// SPDX-License-Identifier: GPL-2.0-or-later

pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Controls.impl
import QtQuick.Controls.Basic as BasicControls
import QtQuick.Templates as T
import Style

T.Menu {
    id: control

    implicitWidth: Math.max(implicitBackgroundWidth + leftInset + rightInset, implicitContentWidth + leftPadding + rightPadding)
    implicitHeight: Math.max(implicitBackgroundHeight + topInset + bottomInset, implicitContentHeight + topPadding + bottomPadding)

    popupType: T.Popup.Item

    padding: NmcStyle.menuPadding
    margins: NmcStyle.spacingSmall
    overlap: NmcStyle.normalBorderWidth

    font: NmcStyle.fontForRole("body-m-regular")

    delegate: MenuItem {}

    contentItem: ListView {
        implicitHeight: contentHeight
        model: control.contentModel
        interactive: Window.window ? contentHeight + control.topPadding + control.bottomPadding > control.height : false
        clip: true
        currentIndex: control.currentIndex

        T.ScrollIndicator.vertical: BasicControls.ScrollIndicator {}
    }

    background: Rectangle {
        implicitWidth: NmcStyle.menuMinimumWidth
        implicitHeight: NmcStyle.menuItemMinimumHeight

        radius: NmcStyle.menuRadius
        color: NmcStyle.menuBackground
        border.width: NmcStyle.normalBorderWidth
        border.color: NmcStyle.menuBorder
    }

    T.Overlay.modal: Rectangle {
        color: NmcStyle.modalOverlay
    }

    T.Overlay.modeless: Rectangle {
        color: Color.transparent(control.palette.shadow, 0.12)
    }
}
