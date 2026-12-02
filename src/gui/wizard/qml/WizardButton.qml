/*
 * SPDX-FileCopyrightText: 2026 Nextcloud GmbH and Nextcloud contributors
 * SPDX-License-Identifier: GPL-2.0-or-later
 */

import QtQuick
import QtQuick.Controls.Basic as BasicControls
import QtQuick.Effects
import QtQuick.Layouts
import Style

BasicControls.Button {
    id: root

    property bool primary: false
    property string variant: primary ? "primary" : "secondary"
    property string iconSource: ""
    property bool iconBeforeText: false
    property bool tintIcon: false
    property color iconTintColor: Style.wizardPrimaryText
    property real cornerRadius: NmcStyle.buttonRadius(width, height)
    property string textSuffix: ""
    property string trailingIconSource: ""
    readonly property color primaryColor: Style.wizardPrimaryButtonBackground
    readonly property color primaryPressedColor: Style.wizardPrimaryButtonPressed
    readonly property color secondaryColor: Style.wizardSecondaryButtonBackground
    readonly property color secondaryPressedColor: Style.wizardSecondaryButtonPressed
    readonly property color secondaryBorderColor: Style.wizardSecondaryButtonBorder
    readonly property color disabledColor: Style.wizardDisabledButtonBackground
    readonly property color disabledBorderColor: Style.wizardDisabledButtonBorder

    implicitHeight: Math.max(
        NmcStyle.buttonMinimumHeight,
        implicitContentHeight + topPadding + bottomPadding
    )

    leftPadding: NmcStyle.buttonHorizontalPadding
    rightPadding: NmcStyle.buttonHorizontalPadding
    topPadding: NmcStyle.buttonVerticalPadding
    bottomPadding: NmcStyle.buttonVerticalPadding

    font: NmcStyle.fontForRole("body-m-regular")

    hoverEnabled: enabled
    Accessible.role: Accessible.Button
    Accessible.name: textSuffix === "" ? text : text + " " + textSuffix

    contentItem: RowLayout {
        spacing: Style.wizardButtonContentSpacing

        Item {
            visible: root.iconSource !== "" && root.iconBeforeText
            Layout.preferredWidth: visible ? Style.smallIconSize : 0
            Layout.preferredHeight: Style.smallIconSize
            Layout.fillWidth: root.text === "" && root.textSuffix === ""

            Image {
                id: leadingIconImage
                objectName: "wizardButtonLeadingIcon"

                anchors.centerIn: parent
                width: Style.smallIconSize
                height: Style.smallIconSize
                visible: !root.tintIcon
                source: root.iconSource !== "" && root.iconBeforeText ? root.iconSource : ""
                sourceSize.width: Style.smallIconSize
                sourceSize.height: Style.smallIconSize
                fillMode: Image.PreserveAspectFit
                Accessible.ignored: true
            }

            MultiEffect {
                objectName: "wizardButtonLeadingIconTint"
                anchors.fill: leadingIconImage
                visible: root.tintIcon
                source: leadingIconImage
                colorization: 1.0
                colorizationColor: root.iconTintColor
                Accessible.ignored: true
            }
        }

        Text {
            objectName: "wizardButtonText"
            Layout.fillWidth: visible
            visible: root.text.length > 0 || root.textSuffix.length > 0
            text: root.textSuffix === "" ? root.text : root.text + " " + root.textSuffix
            font: root.font
            color: NmcStyle.buttonText(
                root.variant,
                root.enabled,
                root.down,
                root.hovered || hoverArea.containsMouse
            )
            horizontalAlignment: Text.AlignHCenter
            verticalAlignment: Text.AlignVCenter
            elide: Text.ElideRight
        }

        Image {
            objectName: "wizardButtonFollowingIcon"
            visible: root.iconSource !== "" && !root.iconBeforeText
            source: root.iconSource !== "" && !root.iconBeforeText ? root.iconSource : ""
            sourceSize.width: Style.smallIconSize
            sourceSize.height: Style.smallIconSize
            Layout.fillWidth: visible && !root.text.length && !root.textSuffix.length
            Layout.minimumWidth: visible ? Style.smallIconSize : 0
            Layout.preferredWidth: visible ? Style.smallIconSize : 0
            Layout.preferredHeight: Style.smallIconSize
            fillMode: Image.PreserveAspectFit
            horizontalAlignment: Image.AlignHCenter
            verticalAlignment: Image.AlignVCenter
            Accessible.ignored: true
        }

        Image {
            id: trailingIcon

            objectName: "wizardButtonTrailingIcon"
            visible: root.trailingIconSource !== ""
            source: root.trailingIconSource
            sourceSize.width: Style.smallIconSize
            sourceSize.height: Style.smallIconSize
            Layout.preferredWidth: visible ? Style.smallIconSize : 0
            Layout.preferredHeight: Style.smallIconSize
            fillMode: Image.PreserveAspectFit
            Accessible.ignored: true
        }
    }

    background: Rectangle {
        radius: root.cornerRadius

        border.width: root.variant === "secondary"
            ? NmcStyle.normalBorderWidth
            : 0

        border.color: NmcStyle.buttonBorder(
            root.variant,
            root.enabled,
            root.down,
            root.hovered || hoverArea.containsMouse
        )

        color: NmcStyle.buttonBackground(
            root.variant,
            root.enabled,
            root.down,
            root.hovered || hoverArea.containsMouse
        )

        Rectangle {
            anchors.fill: parent
            anchors.margins: NmcStyle.thickBorderWidth

            visible: root.enabled && root.visualFocus
            color: "transparent"

            radius: Math.max(
                0,
                parent.radius - NmcStyle.thickBorderWidth
            )

            border.width: NmcStyle.thickBorderWidth
            border.color: NmcStyle.focus
        }
    }

    MouseArea {
        id: hoverArea

        objectName: "wizardButtonHoverArea"
        anchors.fill: parent
        acceptedButtons: Qt.NoButton
        enabled: root.enabled
        hoverEnabled: enabled
        cursorShape: Qt.PointingHandCursor
    }
}
