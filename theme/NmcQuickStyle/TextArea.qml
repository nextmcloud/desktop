// SPDX-FileCopyrightText: 2026 T-Systems International
// SPDX-License-Identifier: GPL-2.0-or-later

pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Controls as QQC
import QtQuick.Controls.impl
import QtQuick.Controls.Basic.impl
import QtQuick.Templates as T
import Style

T.TextArea {
    id: control

    implicitWidth: Math.max(
        contentWidth + leftPadding + rightPadding,
        implicitBackgroundWidth + leftInset + rightInset,
        placeholder.implicitWidth + leftPadding + rightPadding
    )

    implicitHeight: Math.max(
        contentHeight + topPadding + bottomPadding,
        implicitBackgroundHeight + topInset + bottomInset,
        placeholder.implicitHeight + topPadding + bottomPadding
    )

    leftPadding: NmcStyle.fieldHorizontalPadding
    rightPadding: NmcStyle.fieldHorizontalPadding

    topPadding: NmcStyle.fieldVerticalPadding
    bottomPadding: NmcStyle.fieldVerticalPadding

    hoverEnabled: true

    font: NmcStyle.fontForRole("body-m-regular")

    color: NmcStyle.inputText(enabled)

    placeholderTextColor:
        NmcStyle.inputPlaceholder(enabled)

    selectionColor: NmcStyle.accentSubtle
    selectedTextColor: NmcStyle.textOnAccentSubtle

    QQC.ContextMenu.menu: TextEditingContextMenu {
        editor: control
    }

    background: Rectangle {
        implicitWidth: NmcStyle.fieldMinimumWidth
        implicitHeight: NmcStyle.textAreaMinimumHeight

        radius: NmcStyle.fieldRadius

        color: NmcStyle.inputBackground(
            control.enabled
        )

        border.width: control.activeFocus && control.enabled
            ? NmcStyle.thickBorderWidth
            : NmcStyle.normalBorderWidth

        border.color: NmcStyle.inputBorder(
            control.enabled,
            control.activeFocus,
            control.hovered
        )
    }

    PlaceholderText {
        id: placeholder

        x: control.leftPadding
        y: control.topPadding

        width: control.width
            - control.leftPadding
            - control.rightPadding

        height: control.height
            - control.topPadding
            - control.bottomPadding

        text: control.placeholderText
        font: control.font
        color: control.placeholderTextColor

        verticalAlignment: control.verticalAlignment
        horizontalAlignment: control.horizontalAlignment

        visible: !control.length
            && !control.preeditText
            && (!control.activeFocus
                || control.horizontalAlignment !== Qt.AlignHCenter)

        elide: Text.ElideRight
        renderType: control.renderType
    }
}
