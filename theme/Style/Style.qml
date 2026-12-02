// SPDX-FileCopyrightText: 2020 Nextcloud GmbH and Nextcloud contributors
// SPDX-License-Identifier: GPL-2.0-or-later
pragma Singleton

import QtQuick

import com.nextcloud.desktopclient

QtObject {
    readonly property int pixelSize: fontMetrics.font.pixelSize
    readonly property bool darkMode: Theme.darkMode

    // Colors
    readonly property color ncBlue: NmcStyle.accent
    readonly property color ncHeaderTextColor: NmcStyle.textOnAccent
    readonly property color accentColor: UserModel.currentUser ? UserModel.currentUser.accentColor : ncBlue

    readonly property color currentUserHeaderColor: UserModel.currentUser ? UserModel.currentUser.headerColor : ncBlue
    readonly property color currentUserHeaderTextColor: UserModel.currentUser ? UserModel.currentUser.headerTextColor : ncHeaderTextColor
    readonly property color adjustedCurrentUserHeaderColor: Theme.darkMode ? Qt.lighter(currentUserHeaderColor, 2)
                                                                           : Qt.darker(currentUserHeaderColor, 1.5)

    // Account wizard colors
    readonly property color wizardWindowBackground: NmcStyle.background
    readonly property color wizardPrimaryText: NmcStyle.text
    readonly property color wizardSecondaryText: NmcStyle.textRecessive
    readonly property color wizardPlaceholderText: NmcStyle.textRecessive
    readonly property color wizardDisabledText: NmcStyle.disabledText
    readonly property color wizardFieldBackground: NmcStyle.fieldBackground
    readonly property color wizardFieldBorder: NmcStyle.fieldBorder
    readonly property color wizardRowBackground: NmcStyle.rowBackground
    readonly property color wizardRowBorder: NmcStyle.rowBorder
    readonly property color wizardRowDisabledBackground: NmcStyle.rowDisabledBackground
    readonly property color wizardRowDisabledBorder: NmcStyle.rowDisabledBorder
    readonly property color wizardSelectedBackground: NmcStyle.selectedBackground
    readonly property color wizardSelectedBorder: NmcStyle.selectedBorder
    readonly property color wizardRadioAccent: NmcStyle.accent
    readonly property color wizardRadioDisabled: NmcStyle.disabledAccent
    readonly property color wizardSecondaryButtonBackground: NmcStyle.secondaryButtonBackground
    readonly property color wizardSecondaryButtonPressed: NmcStyle.secondaryButtonPressed
    readonly property color wizardSecondaryButtonBorder: NmcStyle.secondaryButtonBorder
    readonly property color wizardDisabledButtonBackground: NmcStyle.disabledButtonBackground
    readonly property color wizardDisabledButtonBorder: NmcStyle.disabledButtonBorder
    readonly property color wizardPrimaryButtonBackground: NmcStyle.primaryButtonBackground
    readonly property color wizardPrimaryButtonPressed: NmcStyle.primaryButtonPressed
    readonly property color wizardWarningBorder: NmcStyle.warning
    readonly property color wizardWarningText: NmcStyle.warning
    readonly property color wizardErrorBorder: NmcStyle.error
    readonly property color wizardErrorText: NmcStyle.error
    readonly property color wizardAvatarPlaceholder: NmcStyle.backgroundSubtle
    readonly property color wizardSelectedText: NmcStyle.textOnAccent
    readonly property color listItemHoverBackground: NmcStyle.backgroundHover

    // ErrorBox colors
    readonly property color errorBoxBackgroundColor: NmcStyle.error
    readonly property int errorBoxStripeWidth: NmcStyle.extraThickBorderWidth

    // InfoBox colors
    readonly property color infoBoxBackgroundColor: NmcStyle.infoSubtle
    readonly property int infoBoxBorderWidth: NmcStyle.normalBorderWidth
    readonly property color infoBoxBorderColor: NmcStyle.info

    // Fonts
    // We are using pixel size because this is cross platform comparable, point size isn't
    readonly property int topLinePixelSize: pixelSize
    readonly property int subLinePixelSize: topLinePixelSize - 2
    readonly property int defaultFontPtSize: fontMetrics.font.pointSize
    readonly property int subheaderFontPtSize: defaultFontPtSize + 2
    readonly property int headerFontPtSize: defaultFontPtSize + 4
    readonly property int titleFontPtSize: defaultFontPtSize + 8

    // Dimensions and sizes
    property int trayWindowWidth: variableSize(400)
    // text input and main windows radius
    property int trayWindowRadius: NmcStyle.radiusSmall
    // dropdown menus radius
    property int halfTrayWindowRadius: NmcStyle.radiusExtraSmall
    property int trayWindowBorderWidth: NmcStyle.normalBorderWidth
    property int trayWindowHeaderHeight: variableSize(50)
    property int trayHorizontalMargin: NmcStyle.spacingStandard
    property int trayModalWidth: 380
    property int trayModalHeight: 490
    property int trayAccountPopupWidth: variableSize(300)
    property int trayAccountActionsMenuWidth: variableSize(340)
    property int trayAccountAppsMenuWidth: variableSize(220)
    property int trayNotificationActionsMenuWidth: variableSize(160)
    property int trayAccountPopupRowHeight: variableSize(44)
    property int trayAccountPopupTopPadding: NmcStyle.spacingSmall
    property int trayAccountPopupActionHeight: variableSize(26)
    property int trayAccountPopupPreviewActionHeight: variableSize(52)
    property int trayAccountPopupDetailedPreviewActionHeight: variableSize(58)
    property int trayAccountPopupCompactSeparatorHeight: variableSize(5)
    property int trayAccountPopupActionVerticalPadding: NmcStyle.spacingMedium
    property int trayAccountPopupAvatarSize: variableSize(30)
    property int trayAccountPopupHoverMargin: NmcStyle.spacingSmall
    property int trayAccountPopupAccountHoverVerticalMargin: NmcStyle.spacingSmall
    property int trayAccountPopupHoverRadius: NmcStyle.radiusExtraSmall
    property int trayAccountPopupRowPadding: NmcStyle.spacingStandard
    property int trayAccountPopupRowSpacing: NmcStyle.spacingStandard
    property real trayAccountPopupRowHoverOpacity: 0.07
    property int trayAccountPopupHoverAnimationDuration: 80
    property int trayAccountPopupPrimaryFontSize: topLinePixelSize
    property int trayAccountPopupSecondaryFontSize: subLinePixelSize
    property int trayAccountPopupChevronFontSize: 18
    property int trayAccountPopupSyncIconSize: NmcStyle.smallIconSize
    property int filesActionsWidth: 380
    property int filesActionsHeight: 350
    property int trayListItemIconSize: accountAvatarSize
    property real thumbnailImageSizeReduction: 0.2  // We reserve some space within the thumbnail "item", here about 20%.
                                                    // This is because we need to also add the added/modified icon and we
                                                    // want them to fit within the general icon size. We also need to know
                                                    // this amount to properly center the sync status icon to the thumbnail
                                                    // images, which will work so long as the thumbnails are left aligned

    property int standardSpacing: trayHorizontalMargin
    property int smallSpacing: NmcStyle.spacingSmall
    property int extraSmallSpacing: NmcStyle.spacingExtraSmall
    property int extraExtraSmallSpacing: 1

    property int iconButtonWidth: 36
    property int standardPrimaryButtonHeight: NmcStyle.standardControlHeight
    readonly property int smallIconSize: NmcStyle.smallIconSize
    readonly property int extraSmallIconSize: NmcStyle.extraSmallIconSize

    readonly property int wizardWindowMargin: NmcStyle.spacingSection
    readonly property int wizardWindowTopMargin: standardSpacing
    readonly property int wizardFooterButtonHeight: NmcStyle.buttonMinimumHeight
    readonly property int wizardButtonHorizontalPadding: NmcStyle.buttonHorizontalPadding
    readonly property int wizardButtonContentSpacing: 6
    readonly property int wizardButtonFontPixelSize: NmcStyle.bodyMediumFontPixelSize
    readonly property int wizardInlineButtonMinimumWidth: 96
    readonly property int wizardChipButtonHeight: NmcStyle.mediumControlHeight
    readonly property int wizardMenuItemHorizontalPadding: wizardSectionSpacing
    readonly property int wizardFooterSpacing: trayAccountPopupActionVerticalPadding
    readonly property int wizardSectionSpacing: trayAccountPopupRowPadding
    readonly property int wizardDialogMaximumWidth: 420
    readonly property int wizardDialogSpacing: wizardSectionSpacing + extraSmallSpacing
    readonly property int wizardDialogRadius: NmcStyle.radiusMedium
    readonly property int wizardBodyFontPixelSize: pixelSize + extraSmallSpacing
    readonly property int wizardTextInputHorizontalPadding: trayAccountPopupRowPadding
    readonly property int wizardTextInputVerticalPadding: trayAccountPopupActionVerticalPadding
    readonly property int wizardTextInputRadius: mediumRoundedButtonRadius
    readonly property int wizardTextAreaHeight: standardPrimaryButtonHeight + wizardSectionSpacing + wizardSectionSpacing
    readonly property int wizardHeaderSpacing: trayAccountPopupActionVerticalPadding
    readonly property int wizardHeaderRowSpacing: trayAccountPopupRowSpacing
    readonly property int wizardHeaderLabelSpacing: extraExtraSmallSpacing
    readonly property int wizardHeaderAvatarSize: trayAccountPopupAvatarSize
    readonly property int wizardHeaderTitleFontPixelSize: pixelSize + trayAccountPopupActionVerticalPadding
    readonly property int wizardHeaderAccountNameFontPixelSize: topLinePixelSize
    readonly property int wizardHeaderAccountServerFontPixelSize: subLinePixelSize
    readonly property int wizardStandaloneWindowMinimumWidth: 520
    readonly property int wizardStandaloneWindowMinimumHeight: 420
    readonly property int dialogWidth: 600
    readonly property int accountWizardWidth: 720
    readonly property int compactDialogHeight: 420
    readonly property int accountWizardSyncOptionsHeight: 520

    // Sharing dialog
    readonly property int sharingDialogWidth: 720
    readonly property int sharingDialogHeight: 500
    readonly property int sharingDialogWindowMargin: 2 * standardSpacing
    readonly property int sharingDialogPaneHeaderHeight: iconButtonWidth
    readonly property int sharingDialogShareListMaximumHeight: 3 * sharingDialogPaneHeaderHeight
    readonly property int sharingDialogSidebarMinimumWidth: sharingDialogWidth / 4
    readonly property int sharingDialogSidebarPreferredWidth: sharingDialogWidth / 3
    readonly property int sharingDialogSidebarMaximumWidth: sharingDialogWidth / 2

    readonly property int activitiesWindowWidth: 680
    readonly property int activitiesWindowHeight: 700
    readonly property int searchWindowWidth: 640
    readonly property int searchWindowHeight: 670
    readonly property int userStatusWindowWidth: 560
    readonly property int userStatusWindowHeight: 700
    readonly property int userStatusWindowMinimumHeight: 560

    // Assistant
    readonly property int assistantWindowWidth: searchWindowWidth
    readonly property int assistantWindowHeight: searchWindowHeight
    readonly property color assistantSelectionGradientStart: "#40519a"
    readonly property color assistantSelectionGradientEnd: "#a84fc4"
    readonly property int assistantTaskTypeSelectorHeight: 42
    readonly property int assistantConversationPickerLeftPadding: wizardSectionSpacing
    readonly property int assistantConversationPickerRightPadding: standardPrimaryButtonHeight
    readonly property int assistantControlFontPixelSize: pixelSize + 3
    readonly property int assistantPopupPadding: NmcStyle.spacingSmall
    readonly property int assistantConversationMaximumVisibleItems: 6
    readonly property int assistantExpandedIndicatorRotation: 180
    readonly property real assistantDisabledOpacity: 0.45
    readonly property real assistantMessageMaximumWidthRatio: 0.78
    readonly property int assistantMessageMinimumWidth: 120
    readonly property int assistantMessageTextWidthPadding: wizardWindowMargin
    readonly property int assistantMessageHeightPadding: 26
    readonly property int assistantEmptyStateMaximumWidth: 360

    property int minActivityHeight: variableSize(32)

    property int minimumScrollBarWidth: NmcStyle.scrollBarWidth
    property real minimumScrollBarThumbSize: 0
    property int currentAccountButtonRadius: 2

    property int normalBorderWidth: NmcStyle.normalBorderWidth
    property int thickBorderWidth: NmcStyle.thickBorderWidth
    property int veryRoundedButtonRadius: NmcStyle.radiusFull
    property int mediumRoundedButtonRadius: NmcStyle.radiusSmall
    property int slightlyRoundedButtonRadius: NmcStyle.radiusExtraSmall
    property double hoverOpacity: 0.7

    property url stateOnlineImageSource: Theme.stateOnlineImageSource
    property url stateOfflineImageSource: Theme.stateOfflineImageSource

    property int accountAvatarSize: (trayWindowHeaderHeight - 16)
    property int accountAvatarStateIndicatorSize: NmcStyle.smallIconSize
    property int folderStateIndicatorSize: NmcStyle.smallIconSize
    property int accountLabelWidth: 128

    property int trayFoldersMenuButtonStateIndicatorBottomOffset: 5

    property int activityListButtonWidth: 42
    property int activityListButtonHeight: NmcStyle.mediumControlHeight
    property int activityListButtonIconSize: 18
    property int minimumActivityItemHeight: NmcStyle.smallControlHeight

    property int talkReplyTextFieldPreferredHeight: 34
    property int talkReplyTextFieldPreferredWidth: 250

    property int activityItemActionPrimaryButtonMinWidth: 100
    property int activityItemActionSecondaryButtonMinWidth: 80

    property int callNotificationPrimaryButtonMinWidth: 100
    property int callNotificationPrimaryButtonMinHeight: NmcStyle.standardControlHeight

    property int roundButtonBackgroundVerticalMargins: 10
    property int roundedButtonBackgroundVerticalMargins: 5

    property int userStatusEmojiSize: NmcStyle.extraSmallIconSize
    property int userStatusAnchorsMargin: NmcStyle.spacingExtraSmall
    property int accountServerAnchorsMargin: 10
    property int accountLabelsSpacing: NmcStyle.spacingSmall
    property int accountsServerMargin: 6
    property int accountLabelsAnchorsMargin: 5
    property int accountLabelsLayoutMargin: NmcStyle.spacingStandard
    property int accountLabelsLayoutTopMargin: 10

    // unified search constants
    readonly property int unifiedSearchDetailHeaderHeight: standardPrimaryButtonHeight
    readonly property int unifiedSearchFilterButtonMinimumWidth: 140
    readonly property real unifiedSearchFilterMenuWidthFactor: 1.5
    readonly property int unifiedSearchProviderMenuMaximumVisibleRows: 8
    readonly property int unifiedSearchPeoplePopupHorizontalMargin: standardPrimaryButtonHeight
    readonly property int unifiedSearchPeoplePopupHeight: 340
    readonly property int unifiedSearchPeoplePopupTopMargin: 150
    readonly property int unifiedSearchProviderHeaderHeight: 44
    readonly property int unifiedSearchPartialMatchesHeaderHeight: standardPrimaryButtonHeight
    readonly property int unifiedSearchPagingRowHeight: unifiedSearchProviderHeaderHeight
    readonly property int unifiedSearchLoadingPlaceholderCount: 3
    readonly property real unifiedSearchLoadingPlaceholderInitialWidthRatio: 0.72
    readonly property real unifiedSearchLoadingPlaceholderWidthStep: 0.07
    readonly property real unifiedSearchLoadingPlaceholderOpacity: 0.55
    readonly property real unifiedSearchPartialMatchOpacity: 0.72
    readonly property int unifiedSearchItemHeight: Math.max(44,
        unifiedSearchResultTitleFontSize * 2 + unifiedSearchResultTextSpacing + 8)
    readonly property int unifiedSearchResultTextLeftMargin: 18
    readonly property int unifiedSearchResultTextRightMargin: NmcStyle.spacingLarge
    readonly property int unifiedSearchResultIconWidth: trayListItemIconSize * (1 - thumbnailImageSizeReduction)
    readonly property int unifiedSearchResultSmallIconWidth: trayListItemIconSize * (1 - thumbnailImageSizeReduction * 2)
    readonly property int unifiedSearchResultIconLeftMargin: NmcStyle.spacingStandard
    readonly property int unifiedSearchResultTitleFontSize: pixelSize + extraSmallSpacing
    readonly property int unifiedSearchResultSublineFontSize: unifiedSearchResultTitleFontSize
    readonly property int unifiedSearchResultTextSpacing: extraSmallSpacing
    readonly property int unifiedSearchResultSectionItemLeftPadding: NmcStyle.spacingLarge
    readonly property int unifiedSearchResultSectionItemVerticalPadding: NmcStyle.spacingMedium
    readonly property int unifiedSearchResultNothingFoundHorizontalMargin: 10
    readonly property int unifiedSearchInputContainerHeight: NmcStyle.standardControlHeight
    readonly property int unifiedSearchInputIconSize: NmcStyle.mediumIconSize
    readonly property int unifiedSearchInputHorizontalPadding: NmcStyle.spacingMedium
    readonly property int unifiedSearchInputControlInset: NmcStyle.spacingSmall
    readonly property int unifiedSearchPlaceholderViewTitleFontPixelSize: pixelSize * 1.25
    readonly property int unifiedSearchPlaceholderViewSublineFontPixelSize: subLinePixelSize * 1.25

    readonly property int radioButtonCustomMarginLeftInner: NmcStyle.spacingSmall
    readonly property int radioButtonCustomMarginLeftOuter: 5
    readonly property int radioButtonCustomRadius: 9
    readonly property int radioButtonIndicatorSize: NmcStyle.smallIconSize

    readonly property var fontMetrics: FontMetrics {}

    readonly property int bigFontPixelSizeResolveConflictsDialog: 20
    readonly property int fontPixelSizeResolveConflictsDialog: 15
    readonly property int minimumWidthResolveConflictsDialog: 600
    readonly property int minimumHeightResolveConflictsDialog: 300

    readonly property int defaultWidthGovernanceLabelsDialog: 400
    readonly property int defaultHeightGovernanceLabelsDialog: 300

    readonly property double trayFolderListButtonWidthScaleFactor: 1.75
    readonly property double trayFolderStatusIndicatorMouseHoverOpacityFactor: 0.2

    // animation durations
    readonly property int shortAnimationDuration: 200
    readonly property int veryLongAnimationDuration: 3000

    // sync status
    property int progressBarPreferredHeight: 9

    property int progressBarWidth: 100
    property int progressBarBackgroundHeight: NmcStyle.progressBarHeight
    property int progressBarContentHeight: NmcStyle.progressBarHeight
    property int progressBarRadius: Math.round(progressBarBackgroundHeight / 2)
    property int progressBarContentBorderWidth: NmcStyle.normalBorderWidth
    property int progressBarBackgroundBorderWidth: NmcStyle.normalBorderWidth

    property int newActivitiesButtonWidth: 150
    property int newActivitiesButtonHeight: NmcStyle.standardControlHeight

    property real newActivitiesBgNormalOpacity: 0.8
    property real newActivitiesBgHoverOpacity: 1.0

    property int newActivityButtonDisappearTimeout: 5000
    property int newActivityButtonDisappearFadeTimeout: 250

    property int activityListScrollToTopTimerInterval: 50

    property int activityListScrollToTopVelocity: 10000

    function variableSize(size) {
        return size * (1 + Math.min(pixelSize / 100, 1));
    }

    // some platforms (e.g. Windows 11) have a transparency set on palette colours, this function removes that
    function colorWithoutTransparency(color) {
        return Qt.rgba(color.r, color.g, color.b, 1)
    }
}
