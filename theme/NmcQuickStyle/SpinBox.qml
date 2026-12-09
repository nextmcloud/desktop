// SPDX-FileCopyrightText: 2026 T-Systems International
// SPDX-License-Identifier: GPL-2.0-or-later

pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Controls as QQC
import QtQuick.Controls.Basic.impl
import QtQuick.Templates as T
import Style

T.SpinBox {
    id: control

    readonly property int arrowAreaWidth: NmcStyle.fieldArrowAreaWidth
    readonly property bool fieldFocused: activeFocus || (contentItem && contentItem.activeFocus)

    implicitWidth: Math.max(implicitBackgroundWidth + leftInset + rightInset, implicitContentWidth + leftPadding + rightPadding)
    implicitHeight: Math.max(implicitBackgroundHeight + topInset + bottomInset, implicitContentHeight + topPadding + bottomPadding)

    leftPadding: NmcStyle.fieldHorizontalPadding + (mirrored ? arrowAreaWidth : 0)
    rightPadding: NmcStyle.fieldHorizontalPadding + (!mirrored ? arrowAreaWidth : 0)
    topPadding: NmcStyle.fieldVerticalPadding
    bottomPadding: NmcStyle.fieldVerticalPadding
    hoverEnabled: true
    font: NmcStyle.fontForRole("body-m-regular")

    validator: IntValidator {
        locale: control.locale.name
        bottom: Math.min(control.from, control.to)
        top: Math.max(control.from, control.to)
    }

    contentItem: TextInput {
        id: editorField
        text: control.displayText
        font: control.font
        color: NmcStyle.inputText(control.enabled)
        selectionColor: NmcStyle.accent
        selectedTextColor: NmcStyle.textOnAccent
        horizontalAlignment: control.mirrored ? Qt.AlignRight : Qt.AlignLeft
        verticalAlignment: Qt.AlignVCenter

        readOnly: !control.editable
        validator: control.validator
        inputMethodHints: control.inputMethodHints
        selectByMouse: control.editable
        clip: true

        QQC.ContextMenu.menu: TextEditingContextMenu {
            editor: editorField
        }
    }

    up.indicator: Rectangle {
        implicitWidth: control.arrowAreaWidth
        implicitHeight: NmcStyle.fieldMinimumHeight / 2
        width: control.arrowAreaWidth
        height: control.height / 2
        x: control.mirrored ? 0 : control.width - width
        y: 0

        radius: NmcStyle.fieldArrowRadius
        color: NmcStyle.fieldArrowBackground(enabled && control.enabled, control.up.pressed, control.up.hovered)

        NmcChevron {
            anchors.centerIn: parent
            direction: Qt.UpArrow
            color: parent.enabled && control.enabled ? NmcStyle.text : NmcStyle.disabledText
        }
    }

    down.indicator: Rectangle {
        implicitWidth: control.arrowAreaWidth
        implicitHeight: NmcStyle.fieldMinimumHeight / 2
        width: control.arrowAreaWidth
        height: control.height / 2
        x: control.mirrored ? 0 : control.width - width
        y: control.height - height

        radius: NmcStyle.fieldArrowRadius
        color: NmcStyle.fieldArrowBackground(enabled && control.enabled, control.down.pressed, control.down.hovered)

        NmcChevron {
            anchors.centerIn: parent
            direction: Qt.DownArrow
            color: parent.enabled && control.enabled ? NmcStyle.text : NmcStyle.disabledText
        }
    }

    background: Rectangle {
        implicitWidth: NmcStyle.spinBoxMinimumWidth
        implicitHeight: NmcStyle.fieldMinimumHeight

        radius: NmcStyle.fieldRadius
        color: NmcStyle.inputBackground(control.enabled)
        border.width: control.fieldFocused ? NmcStyle.thickBorderWidth : NmcStyle.normalBorderWidth
        border.color: NmcStyle.inputBorder(control.enabled, control.fieldFocused, control.hovered)
        antialiasing: true
    }
}
