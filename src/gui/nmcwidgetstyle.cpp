
// SPDX-FileCopyrightText: 2026 T-Systems International
// SPDX-License-Identifier: GPL-2.0-or-later

#include "nmcwidgetstyle.h"

#include "nmcdesignpalette.h"
#include "nmcdesigntokens.h"
#include "theme.h"

#include <QAbstractItemView>
#include <QApplication>
#include <QCheckBox>
#include <QColor>
#include <QLoggingCategory>
#include <QPainter>
#include <QPainterPath>
#include <QPushButton>
#include <QRadioButton>
#include <QStyleFactory>
#include <QStyleOption>
#include <QToolButton>
#include <QWidget>
#include <QtMath>

namespace OCC
{

Q_LOGGING_CATEGORY(lcNmcWidgetStyle, "nextcloud.nmc.widgetstyle", QtInfoMsg)

namespace
{

int odsMetric(const QString &token, int fallback)
{
    const auto value = NmcDesignTokens::metric(token);

    return value >= 0 ? qRound(value) : fallback;
}

QColor odsColor(const QString &token, const QColor &fallback)
{
    const auto value = NmcDesignTokens::color(token, Theme::instance()->darkMode());

    return value.isValid() ? value : fallback;
}

int controlRadius()
{
    return odsMetric(QStringLiteral("radiusSmall"), 8);
}

int indicatorRadius()
{
    return odsMetric(QStringLiteral("radiusExtraSmall"), 6);
}

int normalStrokeWidth()
{
    return odsMetric(QStringLiteral("strokes1"), 1);
}

int thickStrokeWidth()
{
    return odsMetric(QStringLiteral("strokes2"), 2);
}

bool isEnabled(const QStyleOption *option)
{
    return option->state.testFlag(QStyle::State_Enabled);
}

bool isHovered(const QStyleOption *option)
{
    return isEnabled(option) && option->state.testFlag(QStyle::State_MouseOver);
}

bool isPressed(const QStyleOption *option)
{
    return isEnabled(option) && option->state.testFlag(QStyle::State_Sunken);
}

bool isChecked(const QStyleOption *option)
{
    return option->state.testFlag(QStyle::State_On);
}

bool isFocused(const QStyleOption *option)
{
    return isEnabled(option) && option->state.testFlag(QStyle::State_HasFocus);
}

QPalette itemViewPalette(const QPalette &basePalette)
{
    auto palette = basePalette;

    const auto selectionBackground = odsColor(QStringLiteral("coloursShadesAccentsAccentSubtle"), palette.color(QPalette::Highlight));

    const auto selectionText = odsColor(QStringLiteral("coloursShadesAccentsTextOnAccentSubtle"), palette.color(QPalette::HighlightedText));

    for (const auto group : {QPalette::Active, QPalette::Inactive}) {
        palette.setColor(group, QPalette::Highlight, selectionBackground);

        palette.setColor(group, QPalette::HighlightedText, selectionText);
    }

    return palette;
}

qreal pillButtonRadius(const QRectF &rect)
{
    const auto fullRadius = odsMetric(QStringLiteral("radiusFull"), 999);

    return qMin(qreal(fullRadius), qMin(rect.width(), rect.height()) / 2.0);
}

QColor accentColor(const QStyleOption *option)
{
    const auto fallback = option->palette.color(QPalette::Highlight);

    if (!isEnabled(option)) {
        return odsColor(QStringLiteral("coloursInteractionStatesDisabledAccentDisabled"), option->palette.color(QPalette::Disabled, QPalette::Highlight));
    }

    if (isPressed(option)) {
        return odsColor(QStringLiteral("coloursInteractionStatesPressedAccentPressed"), fallback);
    }

    if (isHovered(option)) {
        return odsColor(QStringLiteral("coloursInteractionStatesHoverAccentHover"), fallback);
    }

    return odsColor(QStringLiteral("coloursBasicAccent"), fallback);
}

QColor backgroundColor(const QStyleOption *option)
{
    const auto fallback = option->palette.color(QPalette::Button);

    if (!isEnabled(option)) {
        return odsColor(QStringLiteral("coloursInteractionStatesDisabledBackgroundDisabled"), option->palette.color(QPalette::Disabled, QPalette::Button));
    }

    if (isPressed(option)) {
        return odsColor(QStringLiteral("coloursInteractionStatesPressedBackgroundSubtlePressed"), fallback);
    }

    if (isHovered(option)) {
        return odsColor(QStringLiteral("coloursInteractionStatesHoverBackgroundSubtleHover"), fallback);
    }

    return odsColor(QStringLiteral("coloursBasicBackgroundSubtle"), fallback);
}

QColor strokeColor(const QStyleOption *option)
{
    const auto fallback = option->palette.color(QPalette::Mid);

    if (!isEnabled(option)) {
        return odsColor(QStringLiteral("coloursInteractionStatesDisabledStrokeDisabled"), fallback);
    }

    if (isFocused(option)) {
        return odsColor(QStringLiteral("coloursInteractionStatesFocusFocus"), fallback);
    }

    if (isHovered(option)) {
        return odsColor(QStringLiteral("coloursInteractionStatesHoverStrokeSubtleHover"), fallback);
    }

    return odsColor(QStringLiteral("coloursBasicStrokeSubtle"), fallback);
}

QColor textOnAccentColor(const QStyleOption *option)
{
    if (!isEnabled(option)) {
        return odsColor(QStringLiteral("coloursInteractionStatesDisabledTextOnAccentDisabled"),
                        option->palette.color(QPalette::Disabled, QPalette::HighlightedText));
    }

    return odsColor(QStringLiteral("coloursBasicTextOnAccent"), option->palette.color(QPalette::HighlightedText));
}

QColor focusColor(const QStyleOption *option)
{
    return odsColor(QStringLiteral("coloursInteractionStatesFocusFocus"), option->palette.color(QPalette::WindowText));
}

bool isSupportedPushButton(const QStyleOptionButton *option)
{
    if (!option) {
        return false;
    }

    return !option->features.testFlag(QStyleOptionButton::Flat) && !option->features.testFlag(QStyleOptionButton::HasMenu)
        && !option->features.testFlag(QStyleOptionButton::CommandLinkButton);
}

enum class ButtonVariant {
    Primary,
    Secondary,
    Tertiary,
    Destructive,
};

ButtonVariant buttonVariant(const QStyleOptionButton *option, const QWidget *widget)
{
    if (widget) {
        const auto variant = widget->property("nmcVariant").toString();

        if (variant == QStringLiteral("primary")) {
            return ButtonVariant::Primary;
        }

        if (variant == QStringLiteral("secondary")) {
            return ButtonVariant::Secondary;
        }

        if (variant == QStringLiteral("tertiary")) {
            return ButtonVariant::Tertiary;
        }

        if (variant == QStringLiteral("destructive")) {
            return ButtonVariant::Destructive;
        }

        // Preserve compatibility with the previous property.
        const auto primary = widget->property("nmcPrimary");

        if (primary.isValid()) {
            return primary.toBool() ? ButtonVariant::Primary : ButtonVariant::Secondary;
        }
    }

    return option->features.testFlag(QStyleOptionButton::DefaultButton) ? ButtonVariant::Primary : ButtonVariant::Secondary;
}

QColor destructiveColor(const QStyleOption *option)
{
    if (!isEnabled(option)) {
        return backgroundColor(option);
    }

    if (isPressed(option)) {
        return odsColor(QStringLiteral("coloursFunctionalDestructivePressed"), QColor("#660700"));
    }

    if (isHovered(option)) {
        return odsColor(QStringLiteral("coloursFunctionalDestructiveHovered"), QColor("#970b00"));
    }

    return odsColor(QStringLiteral("coloursFunctionalDestructiveStandard"), QColor("#c20d00"));
}

void drawFocusOutline(QPainter *painter, const QRectF &rect, qreal radius, const QStyleOption *option)
{
    const auto width = thickStrokeWidth();

    painter->setBrush(Qt::NoBrush);
    painter->setPen(QPen(focusColor(option), width));

    const auto inset = width / 2.0;

    painter->drawRoundedRect(rect.adjusted(inset, inset, -inset, -inset), radius, radius);
}

void drawPushButtonBackground(const QStyleOptionButton *option, QPainter *painter, ButtonVariant variant)
{
    painter->save();

    painter->setRenderHint(QPainter::Antialiasing, true);

    const auto width = normalStrokeWidth();
    const auto inset = width / 2.0;

    auto rect = QRectF(option->rect).adjusted(inset, inset, -inset, -inset);

    if (isFocused(option)) {
        rect.adjust(3, 3, -3, -3);
    }

    const auto radius = pillButtonRadius(rect);

    QColor background = Qt::transparent;
    QColor border = Qt::transparent;

    switch (variant) {
    case ButtonVariant::Primary:
        background = accentColor(option);
        border = background;
        break;

    case ButtonVariant::Destructive:
        background = destructiveColor(option);
        border = background;
        break;

    case ButtonVariant::Tertiary:
        if (isEnabled(option) && (isHovered(option) || isPressed(option))) {
            background = backgroundColor(option);
        }
        break;

    case ButtonVariant::Secondary:
        if (!isEnabled(option)) {
            border = odsColor(QStringLiteral("coloursInteractionStatesDisabledStrokeDisabled"), option->palette.color(QPalette::Disabled, QPalette::Mid));

        } else if (isPressed(option)) {
            background = odsColor(QStringLiteral("coloursInteractionStatesPressedBackgroundPressed"), option->palette.color(QPalette::Button));

            border = odsColor(QStringLiteral("coloursInteractionStatesPressedStrokePressed"), option->palette.color(QPalette::WindowText));

        } else if (isHovered(option)) {
            background = odsColor(QStringLiteral("coloursInteractionStatesHoverBackgroundHover"), option->palette.color(QPalette::Button));

            border = odsColor(QStringLiteral("coloursInteractionStatesHoverStrokeHover"), option->palette.color(QPalette::WindowText));

        } else {
            border = odsColor(QStringLiteral("coloursBasicStroke"), option->palette.color(QPalette::WindowText));
        }

        break;
    }

    painter->setBrush(background);
    painter->setPen(QPen(border, width));

    painter->drawRoundedRect(rect, radius, radius);

    if (isFocused(option)) {
        const auto focusRect = QRectF(option->rect);

        drawFocusOutline(painter, focusRect, pillButtonRadius(focusRect), option);
    }

    painter->restore();
}

void drawCheckBoxIndicator(const QStyleOption *option, QPainter *painter)
{
    painter->save();

    painter->setRenderHint(QPainter::Antialiasing, true);

    const bool checked = isChecked(option);

    const bool partiallyChecked = option->state.testFlag(QStyle::State_NoChange);

    const bool selected = checked || partiallyChecked;

    const auto width = normalStrokeWidth();
    const auto inset = width / 2.0 + 1.0;

    const auto rect = QRectF(option->rect).adjusted(inset, inset, -inset, -inset);

    const auto radius = qMin(qreal(indicatorRadius()), rect.width() / 4.0);

    const auto background = selected ? accentColor(option) : backgroundColor(option);

    const auto border = selected ? background : strokeColor(option);

    painter->setBrush(background);
    painter->setPen(QPen(border, width));

    painter->drawRoundedRect(rect, radius, radius);

    if (selected) {
        painter->setBrush(Qt::NoBrush);

        painter->setPen(QPen(textOnAccentColor(option), thickStrokeWidth(), Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));

        if (partiallyChecked) {
            const auto y = rect.center().y();

            painter->drawLine(QPointF(rect.left() + rect.width() * 0.25, y), QPointF(rect.right() - rect.width() * 0.25, y));
        } else {
            QPainterPath checkMark;

            checkMark.moveTo(rect.left() + rect.width() * 0.22, rect.top() + rect.height() * 0.52);

            checkMark.lineTo(rect.left() + rect.width() * 0.42, rect.top() + rect.height() * 0.72);

            checkMark.lineTo(rect.left() + rect.width() * 0.78, rect.top() + rect.height() * 0.28);

            painter->drawPath(checkMark);
        }
    }

    painter->restore();
}

void drawRadioButtonIndicator(const QStyleOption *option, QPainter *painter)
{
    painter->save();

    painter->setRenderHint(QPainter::Antialiasing, true);

    const auto width = thickStrokeWidth();
    const auto inset = width / 2.0 + 1.0;

    const auto rect = QRectF(option->rect).adjusted(inset, inset, -inset, -inset);

    const auto checked = isChecked(option);

    const auto border = checked ? accentColor(option) : strokeColor(option);

    painter->setBrush(backgroundColor(option));
    painter->setPen(QPen(border, width));

    painter->drawEllipse(rect);

    if (checked) {
        const auto dotRadius = qMin(rect.width(), rect.height()) * 0.28;

        painter->setPen(Qt::NoPen);
        painter->setBrush(accentColor(option));

        painter->drawEllipse(rect.center(), dotRadius, dotRadius);
    }

    painter->restore();
}

} // namespace

NmcWidgetStyle::NmcWidgetStyle(QStyle *baseStyle)
    : QProxyStyle(baseStyle)
{
    setObjectName(QStringLiteral("NmcWidgetStyle"));
}

void NmcWidgetStyle::install(const QString &preferredBaseStyle)
{
    if (dynamic_cast<NmcWidgetStyle *>(QApplication::style())) {
        return;
    }

    const auto baseStyleName = preferredBaseStyle.isEmpty() ? QApplication::style()->name() : preferredBaseStyle;

    auto *baseStyle = QStyleFactory::create(baseStyleName);

    if (!baseStyle) {
        qCWarning(lcNmcWidgetStyle) << "Unable to create widget base style:" << baseStyleName << "- using default native style";
    }

    // Preserve the application palette across
    // the widget style change.
    const auto basePalette = QApplication::palette();

    QApplication::setStyle(new NmcWidgetStyle(baseStyle));

    QApplication::setPalette(NmcDesignPalette::create(basePalette, Theme::instance()->darkMode()));

    qCInfo(lcNmcWidgetStyle) << "Installed ODS widget style"
                             << "base style:" << baseStyleName;
}

void NmcWidgetStyle::polish(QWidget *widget)
{
    if (!widget) {
        return;
    }

    QProxyStyle::polish(widget);

    if (qobject_cast<QPushButton *>(widget) || qobject_cast<QCheckBox *>(widget) || qobject_cast<QRadioButton *>(widget)
        || qobject_cast<QToolButton *>(widget)) {
        widget->setAttribute(Qt::WA_Hover, true);
    }

    if (auto *view = qobject_cast<QAbstractItemView *>(widget)) {
        if (view->viewport()) {
            view->viewport()->setAttribute(Qt::WA_Hover, true);
        }
    }
}

void NmcWidgetStyle::drawControl(ControlElement element, const QStyleOption *option, QPainter *painter, const QWidget *widget) const
{
    if (!option || !painter) {
        return;
    }

    if (!NmcDesignTokens::isValid()) {
        QProxyStyle::drawControl(element, option, painter, widget);

        return;
    }

    // Item view selection.
    if (element == CE_ItemViewItem) {
        const auto *item = qstyleoption_cast<const QStyleOptionViewItem *>(option);

        if (item) {
            auto itemOption = *item;

            itemOption.palette = itemViewPalette(item->palette);

            QProxyStyle::drawControl(element, &itemOption, painter, widget);

            return;
        }
    }

    // ODS pill buttons.
    if (element == CE_PushButton) {
        const auto *button = qstyleoption_cast<const QStyleOptionButton *>(option);

        if (isSupportedPushButton(button)) {
            const auto variant = buttonVariant(button, widget);

            drawPushButtonBackground(button, painter, variant);

            auto labelOption = *button;

            labelOption.rect = subElementRect(SE_PushButtonContents, button, widget);

            const auto group = !isEnabled(button) ? QPalette::Disabled : button->palette.currentColorGroup();

            auto textColor = button->palette.color(group, QPalette::ButtonText);

            if (!isEnabled(button)) {
                if (variant == ButtonVariant::Primary) {
                    textColor = textOnAccentColor(button);
                } else {
                    textColor = odsColor(QStringLiteral("coloursInteractionStatesDisabledTextDisabled"), textColor);
                }

            } else {
                switch (variant) {
                case ButtonVariant::Primary:
                    textColor = textOnAccentColor(button);
                    break;

                case ButtonVariant::Destructive:
                    textColor = Qt::white;
                    break;

                case ButtonVariant::Tertiary:
                    if (isPressed(button)) {
                        textColor = odsColor(QStringLiteral("coloursInteractionStatesPressedTextPressed"), textColor);

                    } else if (isHovered(button)) {
                        textColor = odsColor(QStringLiteral("coloursInteractionStatesHoverTextHover"), textColor);

                    } else {
                        textColor = odsColor(QStringLiteral("coloursBasicText"), textColor);
                    }
                    break;

                case ButtonVariant::Secondary:
                    textColor = odsColor(QStringLiteral("coloursBasicText"), textColor);
                    break;
                }
            }

            labelOption.palette.setColor(QPalette::ButtonText, textColor);

            labelOption.palette.setColor(QPalette::WindowText, textColor);

            QProxyStyle::drawControl(CE_PushButtonLabel, &labelOption, painter, widget);

            return;
        }
    }

    QProxyStyle::drawControl(element, option, painter, widget);
}

void NmcWidgetStyle::drawPrimitive(PrimitiveElement element, const QStyleOption *option, QPainter *painter, const QWidget *widget) const
{
    if (!option || !painter || !NmcDesignTokens::isValid()) {
        QProxyStyle::drawPrimitive(element, option, painter, widget);

        return;
    }

    switch (element) {
    case PE_PanelItemViewItem:
    case PE_PanelItemViewRow: {
        const auto *item = qstyleoption_cast<const QStyleOptionViewItem *>(option);

        if (item) {
            auto itemOption = *item;

            itemOption.palette = itemViewPalette(item->palette);

            QProxyStyle::drawPrimitive(element, &itemOption, painter, widget);

            return;
        }

        break;
    }

    case PE_IndicatorCheckBox:
    case PE_IndicatorItemViewItemCheck:
        drawCheckBoxIndicator(option, painter);
        return;

    case PE_IndicatorRadioButton:
        drawRadioButtonIndicator(option, painter);
        return;

    default:
        break;
    }

    QProxyStyle::drawPrimitive(element, option, painter, widget);
}

void NmcWidgetStyle::drawComplexControl(ComplexControl control, const QStyleOptionComplex *option, QPainter *painter, const QWidget *widget) const
{
    if (!option || !painter) {
        return;
    }

    if (!NmcDesignTokens::isValid()) {
        QProxyStyle::drawComplexControl(control, option, painter, widget);

        return;
    }

    if (control == CC_ToolButton) {
        const auto *button = qstyleoption_cast<const QStyleOptionToolButton *>(option);

        if (button && !button->features.testFlag(QStyleOptionToolButton::MenuButtonPopup) && !button->features.testFlag(QStyleOptionToolButton::HasMenu)
            && button->arrowType == Qt::NoArrow && !button->icon.isNull() && button->text.isEmpty()) {
            painter->save();

            painter->setRenderHint(QPainter::Antialiasing, true);

            const auto width = normalStrokeWidth();
            const auto inset = width / 2.0;

            auto rect = QRectF(button->rect).adjusted(inset, inset, -inset, -inset);

            if (isFocused(button)) {
                rect.adjust(3, 3, -3, -3);
            }

            const auto radius = pillButtonRadius(rect);

            QColor background = Qt::transparent;

            auto border = odsColor(QStringLiteral("coloursBasicStroke"), button->palette.color(QPalette::WindowText));

            if (!isEnabled(button)) {
                border = odsColor(QStringLiteral("coloursInteractionStatesDisabledStrokeDisabled"), button->palette.color(QPalette::Disabled, QPalette::Mid));

            } else if (isPressed(button) || isChecked(button)) {
                background = odsColor(QStringLiteral("coloursInteractionStatesPressedBackgroundPressed"), button->palette.color(QPalette::Button));

                border = odsColor(QStringLiteral("coloursInteractionStatesPressedStrokePressed"), border);

            } else if (isHovered(button)) {
                background = odsColor(QStringLiteral("coloursInteractionStatesHoverBackgroundHover"), button->palette.color(QPalette::Button));

                border = odsColor(QStringLiteral("coloursInteractionStatesHoverStrokeHover"), border);
            }

            painter->setBrush(background);
            painter->setPen(QPen(border, width));

            painter->drawRoundedRect(rect, radius, radius);

            if (isFocused(button)) {
                const auto focusRect = QRectF(button->rect);

                drawFocusOutline(painter, focusRect, pillButtonRadius(focusRect), button);
            }

            painter->restore();

            auto labelOption = *button;

            labelOption.rect = subControlRect(CC_ToolButton, button, SC_ToolButton, widget);

            if (!labelOption.rect.isValid()) {
                labelOption.rect = button->rect;
            }

            QProxyStyle::drawControl(CE_ToolButtonLabel, &labelOption, painter, widget);

            return;
        }
    }

    QProxyStyle::drawComplexControl(control, option, painter, widget);
}

int NmcWidgetStyle::pixelMetric(PixelMetric metric, const QStyleOption *option, const QWidget *widget) const
{
    if (!NmcDesignTokens::isValid()) {
        return QProxyStyle::pixelMetric(metric, option, widget);
    }

    switch (metric) {
    case PM_IndicatorWidth:
    case PM_IndicatorHeight:
    case PM_ExclusiveIndicatorWidth:
    case PM_ExclusiveIndicatorHeight:
        return odsMetric(QStringLiteral("sizingComponent8"), 20);

    case PM_CheckBoxLabelSpacing:
    case PM_RadioButtonLabelSpacing:
        return odsMetric(QStringLiteral("spacingComponent3"), 8);

    default:
        return QProxyStyle::pixelMetric(metric, option, widget);
    }
}

QSize NmcWidgetStyle::sizeFromContents(ContentsType type, const QStyleOption *option, const QSize &contentsSize, const QWidget *widget) const
{
    auto size = QProxyStyle::sizeFromContents(type, option, contentsSize, widget);

    if (!NmcDesignTokens::isValid()) {
        return size;
    }

    const auto minimumButtonHeight = odsMetric(QStringLiteral("sizingComponent13"), 40);

    const auto horizontalPadding = odsMetric(QStringLiteral("spacingComponent6"), 20);

    const auto verticalPadding = odsMetric(QStringLiteral("spacingComponent3"), 8);

    if (type == CT_ToolButton) {
        const auto *button = qstyleoption_cast<const QStyleOptionToolButton *>(option);

        if (button && !button->features.testFlag(QStyleOptionToolButton::MenuButtonPopup) && !button->features.testFlag(QStyleOptionToolButton::HasMenu)
            && button->arrowType == Qt::NoArrow && button->text.isEmpty() && !button->icon.isNull()) {
            const auto side = qMax(minimumButtonHeight, qMax(size.width(), size.height()));

            return QSize(side, side);
        }
    }

    if (type == CT_PushButton) {
        const auto *button = qstyleoption_cast<const QStyleOptionButton *>(option);

        if (isSupportedPushButton(button)) {
            const auto contentHeight = qMax(contentsSize.height(), button->fontMetrics.height());

            size.setHeight(qMax(size.height(), qMax(minimumButtonHeight, contentHeight + 2 * verticalPadding)));

            // Keep icon-only push buttons circular.
            if (button->text.isEmpty() && !button->icon.isNull()) {
                const auto side = qMax(size.width(), size.height());

                return QSize(side, side);
            }

            size.setWidth(qMax(size.width(), contentsSize.width() + 2 * horizontalPadding));
        }
    }

    return size;
}

} // namespace OCC
