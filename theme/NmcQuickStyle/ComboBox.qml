// SPDX-FileCopyrightText: 2026 T-Systems International
// SPDX-License-Identifier: GPL-2.0-or-later

pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Controls as QQC
import QtQuick.Controls.Basic.impl
import QtQuick.Templates as T
import QtQuick.Window as QW
import Style

T.ComboBox {
    id: control

    readonly property color foregroundColor: NmcStyle.inputText(enabled)
    readonly property bool fieldFocused: activeFocus || (editable && contentItem && contentItem.activeFocus)

    implicitWidth: Math.max(implicitBackgroundWidth + leftInset + rightInset, implicitContentWidth + leftPadding + rightPadding)
    implicitHeight: Math.max(implicitBackgroundHeight + topInset + bottomInset, implicitContentHeight + topPadding + bottomPadding, implicitIndicatorHeight + topPadding + bottomPadding)

    padding: NmcStyle.fieldHorizontalPadding
    leftPadding: padding + (mirrored && indicator && indicator.visible ? indicator.width : 0)
    rightPadding: padding + (!mirrored && indicator && indicator.visible ? indicator.width : 0)
    topPadding: NmcStyle.fieldVerticalPadding
    bottomPadding: NmcStyle.fieldVerticalPadding
    spacing: NmcStyle.spacingMedium
    hoverEnabled: true
    font: NmcStyle.fontForRole("body-m-regular")

    delegate: T.ItemDelegate {
        id: entry

        required property var model
        required property int index

        readonly property color foregroundColor: NmcStyle.menuItemText(enabled, down, highlighted)

        width: ListView.view ? ListView.view.width : control.width
        implicitHeight: Math.max(NmcStyle.menuItemMinimumHeight, implicitContentHeight + topPadding + bottomPadding)
        text: model[control.textRole]
        font: NmcStyle.fontForRole(control.currentIndex === index ? "body-m-bold" : "body-m-regular")
        highlighted: control.highlightedIndex === index
        hoverEnabled: control.hoverEnabled
        leftPadding: NmcStyle.menuItemHorizontalPadding
        rightPadding: NmcStyle.menuItemHorizontalPadding
        topPadding: NmcStyle.menuItemVerticalPadding
        bottomPadding: NmcStyle.menuItemVerticalPadding

        contentItem: Text {
            text: entry.text
            font: entry.font
            color: entry.foregroundColor
            verticalAlignment: Text.AlignVCenter
            horizontalAlignment: entry.mirrored ? Text.AlignRight : Text.AlignLeft
            elide: Text.ElideRight
        }

        background: Rectangle {
            radius: NmcStyle.menuItemRadius
            color: NmcStyle.menuItemBackground(entry.enabled, entry.down, entry.highlighted, entry.hovered)
            border.width: entry.enabled && entry.visualFocus ? NmcStyle.normalBorderWidth : 0
            border.color: NmcStyle.focus
        }
    }

    indicator: Item {
        implicitWidth: NmcStyle.fieldArrowAreaWidth
        implicitHeight: NmcStyle.fieldArrowSize
        x: control.mirrored ? 0 : control.width - width
        y: control.topPadding + (control.availableHeight - height) / 2

        NmcChevron {
            anchors.centerIn: parent
            color: control.foregroundColor
            direction: control.popup.visible ? Qt.UpArrow : Qt.DownArrow
        }
    }

    contentItem: T.TextField {
        id: editorField
        implicitHeight: contentHeight
        leftPadding: 0
        rightPadding: 0
        topPadding: 0
        bottomPadding: 0

        text: control.editable ? control.editText : control.displayText
        enabled: control.enabled && control.editable
        autoScroll: control.editable
        readOnly: control.down || !control.editable
        inputMethodHints: control.inputMethodHints
        validator: control.validator
        selectByMouse: control.selectTextByMouse

        font: control.font
        color: control.foregroundColor
        selectionColor: NmcStyle.accent
        selectedTextColor: NmcStyle.textOnAccent
        verticalAlignment: Text.AlignVCenter
        horizontalAlignment: control.mirrored ? Text.AlignRight : Text.AlignLeft
        clip: true

        QQC.ContextMenu.menu: TextEditingContextMenu {
            editor: editorField
        }
    }

    background: Rectangle {
        implicitWidth: NmcStyle.fieldMinimumWidth
        implicitHeight: NmcStyle.fieldMinimumHeight

        radius: NmcStyle.fieldRadius
        color: NmcStyle.inputBackground(control.enabled)
        border.width: control.fieldFocused ? NmcStyle.thickBorderWidth : NmcStyle.normalBorderWidth
        border.color: NmcStyle.inputBorder(control.enabled, control.fieldFocused, control.hovered)
        visible: !control.flat || control.down || control.fieldFocused || control.hovered
        antialiasing: true
    }

    popup: T.Popup {
        y: control.height + NmcStyle.comboBoxPopupSpacing
        width: control.width
        implicitHeight: contentItem.implicitHeight + topPadding + bottomPadding
        height: Math.min(implicitHeight, Math.max(0, control.QW.Window.height - topMargin - bottomMargin))
        margins: NmcStyle.spacingMedium
        padding: NmcStyle.menuPadding
        font: control.font
        palette: control.palette
        popupType: T.Popup.Item

        contentItem: ListView {
            clip: true
            implicitHeight: contentHeight
            model: control.delegateModel
            currentIndex: control.highlightedIndex
            highlightMoveDuration: 0

            T.ScrollIndicator.vertical: ScrollIndicator {}
        }

        background: Rectangle {
            radius: NmcStyle.menuRadius
            color: NmcStyle.menuBackground
            border.width: NmcStyle.normalBorderWidth
            border.color: NmcStyle.menuBorder
            antialiasing: true
        }
    }
}
