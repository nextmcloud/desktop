
// SPDX-FileCopyrightText: 2026 T-Systems International
// SPDX-License-Identifier: GPL-2.0-or-later

#include "nmcwidgetstyle.h"

#include "nmcdesignpalette.h"
#include "nmcdesigntokens.h"
#include "theme.h"

#include <QAbstractItemView>
#include <QAbstractSpinBox>
#include <QApplication>
#include <QCheckBox>
#include <QColor>
#include <QComboBox>
#include <QLineEdit>
#include <QLoggingCategory>
#include <QMenu>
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

int fieldMinimumHeight()
{
    return odsMetric(QStringLiteral("sizingComponent13"), 40);
}

int fieldHorizontalPadding()
{
    return odsMetric(QStringLiteral("spacingComponent4"), 12);
}

int fieldVerticalPadding()
{
    return odsMetric(QStringLiteral("spacingComponent3"), 8);
}

int fieldArrowAreaWidth()
{
    return odsMetric(QStringLiteral("sizingComponent12"), 32);
}

int fieldArrowSize()
{
    return odsMetric(QStringLiteral("sizingComponent7"), 16);
}

int fieldContentHeight(const QStyleOption *option)
{
    return option ? option->fontMetrics.height() : 0;
}

bool isSupportedLineEdit(const QWidget *widget)
{
    const auto *lineEdit = qobject_cast<const QLineEdit *>(widget);

    if (!lineEdit || !lineEdit->hasFrame()) {
        return false;
    }

    // Embedded editors are styled by their parent complex control.
    for (auto *parent = lineEdit->parentWidget(); parent; parent = parent->parentWidget()) {
        if (qobject_cast<const QAbstractSpinBox *>(parent) || qobject_cast<const QComboBox *>(parent)) {
            return false;
        }
    }

    return true;
}

bool isSupportedSpinBox(const QStyleOptionComplex *option)
{
    const auto *spinBox = qstyleoption_cast<const QStyleOptionSpinBox *>(option);
    return spinBox && spinBox->frame;
}

bool isSupportedComboBox(const QStyleOptionComplex *option)
{
    const auto *comboBox = qstyleoption_cast<const QStyleOptionComboBox *>(option);
    return comboBox && comboBox->frame;
}

bool isEmbeddedFieldEditor(const QWidget *widget)
{
    const auto *lineEdit = qobject_cast<const QLineEdit *>(widget);

    if (!lineEdit) {
        return false;
    }

    if (const auto *spinBox = qobject_cast<const QAbstractSpinBox *>(lineEdit->parentWidget())) {
        return spinBox->hasFrame();
    }

    if (const auto *comboBox = qobject_cast<const QComboBox *>(lineEdit->parentWidget())) {
        return comboBox->hasFrame();
    }

    return false;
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

QColor fieldBackgroundColor(const QStyleOption *option)
{
    if (!isEnabled(option)) {
        return odsColor(QStringLiteral("coloursInteractionStatesDisabledBackgroundDisabled"), option->palette.color(QPalette::Disabled, QPalette::Base));
    }

    return odsColor(QStringLiteral("coloursBasicBackground"), option->palette.color(QPalette::Base));
}

QColor fieldBorderColor(const QStyleOption *option)
{
    const auto fallback = option->palette.color(QPalette::Mid);

    if (!isEnabled(option)) {
        return odsColor(QStringLiteral("coloursInteractionStatesDisabledStrokeDisabled"), fallback);
    }

    if (isFocused(option)) {
        return odsColor(QStringLiteral("coloursInteractionStatesFocusStrokeActive"), focusColor(option));
    }

    if (isHovered(option)) {
        return odsColor(QStringLiteral("coloursInteractionStatesHoverStrokeSubtleHover"), fallback);
    }

    return odsColor(QStringLiteral("coloursBasicStrokeSubtle"), fallback);
}

void drawInputField(const QStyleOption *option, QPainter *painter)
{
    painter->save();

    painter->setRenderHint(QPainter::Antialiasing, true);

    const auto width = isFocused(option) ? thickStrokeWidth() : normalStrokeWidth();

    const auto inset = width / 2.0;

    const auto rect = QRectF(option->rect).adjusted(inset, inset, -inset, -inset);

    const auto radius = qreal(controlRadius());

    painter->setBrush(fieldBackgroundColor(option));

    painter->setPen(QPen(fieldBorderColor(option), width));

    painter->drawRoundedRect(rect, radius, radius);

    painter->restore();
}

void drawFieldArrow(QPainter *painter, const QRect &rect, const QStyleOption *option, Qt::ArrowType arrow, bool enabled)
{
    if (!rect.isValid()) {
        return;
    }

    painter->save();
    painter->setRenderHint(QPainter::Antialiasing, true);

    const auto color = enabled
        ? odsColor(QStringLiteral("coloursBasicText"), option->palette.color(QPalette::Text))
        : odsColor(QStringLiteral("coloursInteractionStatesDisabledTextDisabled"), option->palette.color(QPalette::Disabled, QPalette::Text));

    const auto center = QRectF(rect).center();
    const auto size = qMin(qreal(fieldArrowSize()), qreal(qMin(rect.width(), rect.height())));
    const auto halfWidth = size * 0.28;
    const auto halfHeight = size * 0.15;

    QPainterPath path;

    if (arrow == Qt::UpArrow) {
        path.moveTo(center.x() - halfWidth, center.y() + halfHeight);
        path.lineTo(center.x(), center.y() - halfHeight);
        path.lineTo(center.x() + halfWidth, center.y() + halfHeight);
    } else {
        path.moveTo(center.x() - halfWidth, center.y() - halfHeight);
        path.lineTo(center.x(), center.y() + halfHeight);
        path.lineTo(center.x() + halfWidth, center.y() - halfHeight);
    }

    painter->setBrush(Qt::NoBrush);
    painter->setPen(QPen(color, thickStrokeWidth(), Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
    painter->drawPath(path);
    painter->restore();
}

void drawFieldSubControlBackground(QPainter *painter, const QRect &rect, const QStyleOptionComplex *option, QStyle::SubControl subControl, bool enabled)
{
    if (!enabled || !rect.isValid() || !option->activeSubControls.testFlag(subControl)) {
        return;
    }

    if (!isHovered(option) && !isPressed(option)) {
        return;
    }

    painter->save();
    painter->setRenderHint(QPainter::Antialiasing, true);

    const auto color = isPressed(option) ? odsColor(QStringLiteral("coloursInteractionStatesPressedBackgroundPressed"), option->palette.color(QPalette::Button))
                                         : odsColor(QStringLiteral("coloursInteractionStatesHoverBackgroundHover"), option->palette.color(QPalette::Button));

    const auto radius = qreal(indicatorRadius());

    painter->setPen(Qt::NoPen);
    painter->setBrush(color);
    painter->drawRoundedRect(QRectF(rect).adjusted(2, 2, -2, -2), radius, radius);
    painter->restore();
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

int menuPadding()
{
    return odsMetric(QStringLiteral("spacingComponent2"), 4);
}

int menuItemHorizontalPadding()
{
    return odsMetric(QStringLiteral("spacingComponent4"), 12);
}

int menuItemVerticalPadding()
{
    return odsMetric(QStringLiteral("spacingComponent3"), 8);
}

int menuItemMinimumHeight()
{
    return odsMetric(QStringLiteral("sizingComponent13"), 40);
}

int menuIconSize()
{
    return odsMetric(QStringLiteral("sizingComponent7"), 16);
}

int menuItemSpacing()
{
    return odsMetric(QStringLiteral("spacingComponent3"), 8);
}

bool isSupportedMenuItem(const QStyleOptionMenuItem *option)
{
    return option
        && (option->menuItemType == QStyleOptionMenuItem::Normal || option->menuItemType == QStyleOptionMenuItem::DefaultItem
            || option->menuItemType == QStyleOptionMenuItem::SubMenu
            || (option->menuItemType == QStyleOptionMenuItem::Separator && option->text.isEmpty() && option->icon.isNull()));
}

QColor menuBackgroundColor(const QStyleOption *option)
{
    return odsColor(QStringLiteral("coloursBasicBackground"), option->palette.color(QPalette::Window));
}

QColor menuBorderColor(const QStyleOption *option)
{
    return odsColor(QStringLiteral("coloursBasicStrokeSubtle"), option->palette.color(QPalette::Mid));
}

QColor menuItemBackgroundColor(const QStyleOptionMenuItem *option)
{
    if (!isEnabled(option)) {
        return Qt::transparent;
    }

    if (isPressed(option)) {
        return odsColor(QStringLiteral("coloursInteractionStatesPressedAccentSubtlePressed"), option->palette.color(QPalette::Highlight));
    }

    if (option->state.testFlag(QStyle::State_Selected)) {
        return odsColor(QStringLiteral("coloursShadesAccentsAccentSubtle"), option->palette.color(QPalette::Highlight));
    }

    return Qt::transparent;
}

QColor menuItemTextColor(const QStyleOptionMenuItem *option)
{
    if (!isEnabled(option)) {
        return odsColor(QStringLiteral("coloursInteractionStatesDisabledTextDisabled"), option->palette.color(QPalette::Disabled, QPalette::Text));
    }

    if (isPressed(option) || option->state.testFlag(QStyle::State_Selected)) {
        return odsColor(QStringLiteral("coloursShadesAccentsTextOnAccentSubtle"), option->palette.color(QPalette::HighlightedText));
    }

    return odsColor(QStringLiteral("coloursBasicText"), option->palette.color(QPalette::Text));
}

void drawMenuPanel(const QStyleOption *option, QPainter *painter)
{
    painter->save();
    painter->setRenderHint(QPainter::Antialiasing, true);

    const auto width = normalStrokeWidth();
    const auto inset = width / 2.0;
    const auto rect = QRectF(option->rect).adjusted(inset, inset, -inset, -inset);
    const auto radius = qreal(controlRadius());

    painter->setBrush(menuBackgroundColor(option));
    painter->setPen(QPen(menuBorderColor(option), width));
    painter->drawRoundedRect(rect, radius, radius);

    painter->restore();
}

void drawMenuSeparator(const QStyleOptionMenuItem *option, QPainter *painter)
{
    painter->save();

    const auto padding = menuItemHorizontalPadding();
    const auto y = QRectF(option->rect).center().y();

    painter->setPen(QPen(menuBorderColor(option), normalStrokeWidth()));
    painter->drawLine(QPointF(option->rect.left() + padding, y), QPointF(option->rect.right() - padding, y));

    painter->restore();
}

void drawMenuItemBackground(const QStyleOptionMenuItem *option, QPainter *painter)
{
    const auto color = menuItemBackgroundColor(option);

    if (color.alpha() == 0) {
        return;
    }

    painter->save();
    painter->setRenderHint(QPainter::Antialiasing, true);
    painter->setPen(Qt::NoPen);
    painter->setBrush(color);

    const auto rect = QRectF(option->rect);
    const auto radius = qreal(indicatorRadius());

    painter->drawRoundedRect(rect, radius, radius);
    painter->restore();
}

void drawMenuCheckMark(QPainter *painter, const QRect &rect, const QColor &color, bool exclusive)
{
    painter->save();
    painter->setRenderHint(QPainter::Antialiasing, true);

    const auto area = QRectF(rect);
    const auto center = area.center();

    if (exclusive) {
        const auto radius = qMin(area.width(), area.height()) * 0.22;

        painter->setPen(Qt::NoPen);
        painter->setBrush(color);
        painter->drawEllipse(center, radius, radius);
    } else {
        QPainterPath path;

        path.moveTo(area.left() + area.width() * 0.18, area.top() + area.height() * 0.52);
        path.lineTo(area.left() + area.width() * 0.40, area.top() + area.height() * 0.74);
        path.lineTo(area.left() + area.width() * 0.82, area.top() + area.height() * 0.28);

        painter->setBrush(Qt::NoBrush);
        painter->setPen(QPen(color, thickStrokeWidth(), Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
        painter->drawPath(path);
    }

    painter->restore();
}

void drawMenuSubMenuArrow(QPainter *painter, const QRect &rect, const QColor &color, bool rtl)
{
    painter->save();
    painter->setRenderHint(QPainter::Antialiasing, true);

    const auto center = QRectF(rect).center();
    const auto size = qMin(rect.width(), rect.height());
    const auto halfWidth = size * 0.15;
    const auto halfHeight = size * 0.28;
    const auto direction = rtl ? -1.0 : 1.0;

    QPainterPath path;

    path.moveTo(center.x() - direction * halfWidth, center.y() - halfHeight);
    path.lineTo(center.x() + direction * halfWidth, center.y());
    path.lineTo(center.x() - direction * halfWidth, center.y() + halfHeight);

    painter->setBrush(Qt::NoBrush);
    painter->setPen(QPen(color, thickStrokeWidth(), Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
    painter->drawPath(path);

    painter->restore();
}

int menuCheckColumnWidth(const QStyleOptionMenuItem *option)
{
    return option->menuHasCheckableItems || option->checkType != QStyleOptionMenuItem::NotCheckable ? menuIconSize() + menuItemSpacing() : 0;
}

int menuIconColumnWidth(const QStyleOptionMenuItem *option)
{
    return option->maxIconWidth > 0 || !option->icon.isNull() ? qMax(menuIconSize(), option->maxIconWidth) + menuItemSpacing() : 0;
}

int menuShortcutColumnWidth(const QStyleOptionMenuItem *option)
{
    return option->reservedShortcutWidth > 0 ? option->reservedShortcutWidth + menuItemSpacing() * 2 : 0;
}

int menuArrowColumnWidth()
{
    return menuIconSize() + menuItemSpacing();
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

    if (isSupportedLineEdit(widget) || qobject_cast<QAbstractSpinBox *>(widget) || qobject_cast<QComboBox *>(widget)) {
        widget->setAttribute(Qt::WA_Hover, true);
    }

    if (auto *view = qobject_cast<QAbstractItemView *>(widget)) {
        if (view->viewport()) {
            view->viewport()->setAttribute(Qt::WA_Hover, true);
        }
    }

#ifdef Q_OS_MACOS
    if (NmcDesignTokens::isValid()) {
        const auto *spinBox = qobject_cast<const QAbstractSpinBox *>(widget);
        const auto *comboBox = qobject_cast<const QComboBox *>(widget);

        if (isSupportedLineEdit(widget) || isEmbeddedFieldEditor(widget) || (spinBox && spinBox->hasFrame()) || (comboBox && comboBox->hasFrame())) {
            widget->setAttribute(Qt::WA_MacShowFocusRect, false);
        }
    }
#endif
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

    // ODS menu items.
    if (element == CE_MenuItem && qobject_cast<const QMenu *>(widget)) {
        const auto *menuItem = qstyleoption_cast<const QStyleOptionMenuItem *>(option);

        if (isSupportedMenuItem(menuItem)) {
            if (menuItem->menuItemType == QStyleOptionMenuItem::Separator) {
                drawMenuSeparator(menuItem, painter);
                return;
            }

            drawMenuItemBackground(menuItem, painter);

            painter->save();
            painter->setClipRect(menuItem->rect, Qt::IntersectClip);

            const auto foreground = menuItemTextColor(menuItem);
            const auto padding = menuItemHorizontalPadding();
            const auto iconSize = menuIconSize();
            const auto checkWidth = menuCheckColumnWidth(menuItem);
            const auto iconWidth = menuIconColumnWidth(menuItem);
            const auto shortcutWidth = menuShortcutColumnWidth(menuItem);
            const auto arrowWidth = menuArrowColumnWidth();
            const auto rtl = menuItem->direction == Qt::RightToLeft;
            const auto rect = menuItem->rect;
            const auto centerY = rect.top() + (rect.height() - iconSize) / 2;

            auto x = rect.left() + padding;

            const auto visual = [&](const QRect &area) {
                return visualRect(menuItem->direction, rect, area);
            };

            // Checkmark column.
            if (checkWidth > 0) {
                if (menuItem->checked && menuItem->checkType != QStyleOptionMenuItem::NotCheckable) {
                    const QRect checkRect(x, centerY, iconSize, iconSize);
                    drawMenuCheckMark(painter, visual(checkRect), foreground, menuItem->checkType == QStyleOptionMenuItem::Exclusive);
                }

                x += checkWidth;
            }

            // Icon column.
            if (iconWidth > 0) {
                if (!menuItem->icon.isNull()) {
                    const QRect iconRect(x, centerY, iconSize, iconSize);
                    const auto mode = isEnabled(menuItem) ? QIcon::Normal : QIcon::Disabled;
                    const auto state = menuItem->checked ? QIcon::On : QIcon::Off;

                    menuItem->icon.paint(painter, visual(iconRect), Qt::AlignCenter, mode, state);
                }

                x += iconWidth;
            }

            // Action text and shortcut.
            const auto shortcutIndex = menuItem->text.indexOf(QLatin1Char('\t'));
            const auto text = shortcutIndex >= 0 ? menuItem->text.left(shortcutIndex) : menuItem->text;
            const auto shortcut = shortcutIndex >= 0 ? menuItem->text.mid(shortcutIndex + 1) : QString();

            const auto contentRight = rect.right() + 1 - padding - arrowWidth;
            const auto textWidth = qMax(0, contentRight - shortcutWidth - x);

            const QRect textRect(x, rect.top() + 1, textWidth, rect.height());

            auto font = menuItem->font;

            if (menuItem->menuItemType == QStyleOptionMenuItem::DefaultItem) {
                font.setBold(true);
            }

            painter->setFont(font);
            painter->setPen(foreground);

            auto textFlags = int(visualAlignment(menuItem->direction, Qt::AlignLeft | Qt::AlignVCenter)) | Qt::TextSingleLine | Qt::TextShowMnemonic;

            if (!styleHint(SH_UnderlineShortcut, menuItem, widget)) {
                textFlags |= Qt::TextHideMnemonic;
            }

            const QFontMetrics fontMetrics(font);
            const auto elidedText = fontMetrics.elidedText(text, Qt::ElideRight, textWidth, Qt::TextShowMnemonic);

            painter->drawText(visual(textRect), textFlags, elidedText);

            // Shortcut column.
            if (!shortcut.isEmpty() && shortcutWidth > 0) {
                const QRect shortcutRect(contentRight - shortcutWidth, rect.top() + 1, shortcutWidth, rect.height());

                painter->setFont(menuItem->font);
                painter->drawText(visual(shortcutRect), visualAlignment(menuItem->direction, Qt::AlignRight | Qt::AlignVCenter) | Qt::TextSingleLine, shortcut);
            }

            // Submenu indicator.
            if (menuItem->menuItemType == QStyleOptionMenuItem::SubMenu) {
                const QRect arrowRect(rect.right() + 1 - padding - iconSize, centerY, iconSize, iconSize);

                drawMenuSubMenuArrow(painter, visual(arrowRect), foreground, rtl);
            }

            painter->restore();
            return;
        }
    }

    // The menu panel already paints the background.
    if (element == CE_MenuEmptyArea && qobject_cast<const QMenu *>(widget)) {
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

    // ODS combo box labels.
    if (element == CE_ComboBoxLabel) {
        const auto *comboBox = qstyleoption_cast<const QStyleOptionComboBox *>(option);

        if (comboBox && isSupportedComboBox(comboBox)) {
            // Editable combo boxes render their text through QLineEdit.
            if (comboBox->editable) {
                QProxyStyle::drawControl(element, option, painter, widget);
                return;
            }

            auto textRect = subControlRect(CC_ComboBox, comboBox, SC_ComboBoxEditField, widget);

            painter->save();
            painter->setClipRect(textRect, Qt::IntersectClip);

            if (!comboBox->currentIcon.isNull()) {
                const auto iconSize = comboBox->iconSize.boundedTo(textRect.size());
                const auto spacing = odsMetric(QStringLiteral("spacingComponent3"), 8);
                const bool rtl = comboBox->direction == Qt::RightToLeft;

                const QRect iconRect(rtl ? textRect.right() - iconSize.width() + 1 : textRect.left(),
                                     textRect.center().y() - iconSize.height() / 2,
                                     iconSize.width(),
                                     iconSize.height());

                comboBox->currentIcon.paint(painter, iconRect, Qt::AlignCenter, isEnabled(comboBox) ? QIcon::Normal : QIcon::Disabled);

                if (rtl) {
                    textRect.adjust(0, 0, -(iconSize.width() + spacing), 0);
                } else {
                    textRect.adjust(iconSize.width() + spacing, 0, 0, 0);
                }
            }

            const auto alignment = visualAlignment(comboBox->direction, Qt::AlignLeft | Qt::AlignVCenter);
            const auto text = comboBox->fontMetrics.elidedText(comboBox->currentText, Qt::ElideRight, qMax(0, textRect.width()));

            drawItemText(painter, textRect, alignment, comboBox->palette, isEnabled(comboBox), text, QPalette::ButtonText);

            painter->restore();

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

            if (!button->text.isEmpty()) {
                labelOption.rect.translate(0, 1);
            }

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

    case PE_PanelLineEdit:
        if (isEmbeddedFieldEditor(widget)) {
            return;
        }

        if (isSupportedLineEdit(widget)) {
            drawInputField(option, painter);
            return;
        }
        break;

    case PE_FrameLineEdit:
        if (isEmbeddedFieldEditor(widget)) {
            return;
        }
        break;

    case PE_IndicatorCheckBox:
    case PE_IndicatorItemViewItemCheck:
        drawCheckBoxIndicator(option, painter);
        return;

    case PE_IndicatorRadioButton:
        drawRadioButtonIndicator(option, painter);
        return;

    case PE_PanelMenu:
        if (qobject_cast<const QMenu *>(widget)) {
            drawMenuPanel(option, painter);
            return;
        }
        break;

    case PE_FrameMenu:
        if (qobject_cast<const QMenu *>(widget)) {
            // The frame is already painted by drawMenuPanel().
            return;
        }
        break;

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

    // ODS spin boxes.
    if (control == CC_SpinBox && isSupportedSpinBox(option)) {
        const auto *spinBox = qstyleoption_cast<const QStyleOptionSpinBox *>(option);

        drawInputField(spinBox, painter);

        if (spinBox->buttonSymbols != QAbstractSpinBox::NoButtons) {
            const auto upRect = subControlRect(CC_SpinBox, spinBox, SC_SpinBoxUp, widget);
            const auto downRect = subControlRect(CC_SpinBox, spinBox, SC_SpinBoxDown, widget);

            const bool upEnabled = isEnabled(spinBox) && spinBox->stepEnabled.testFlag(QAbstractSpinBox::StepUpEnabled);
            const bool downEnabled = isEnabled(spinBox) && spinBox->stepEnabled.testFlag(QAbstractSpinBox::StepDownEnabled);

            const auto drawStep = [&](SubControl subControl, const QRect &rect, bool enabled, Qt::ArrowType arrow) {
                if (!spinBox->subControls.testFlag(subControl)) {
                    return;
                }

                drawFieldSubControlBackground(painter, rect, spinBox, subControl, enabled);

                if (spinBox->buttonSymbols == QAbstractSpinBox::PlusMinus) {
                    auto indicatorOption = *spinBox;
                    indicatorOption.rect = rect;
                    indicatorOption.state.setFlag(State_Enabled, enabled);

                    QProxyStyle::drawPrimitive(arrow == Qt::UpArrow ? PE_IndicatorSpinPlus : PE_IndicatorSpinMinus, &indicatorOption, painter, widget);
                } else {
                    drawFieldArrow(painter, rect, spinBox, arrow, enabled);
                }
            };

            drawStep(SC_SpinBoxUp, upRect, upEnabled, Qt::UpArrow);
            drawStep(SC_SpinBoxDown, downRect, downEnabled, Qt::DownArrow);
        }

        return;
    }

    // ODS combo boxes.
    if (control == CC_ComboBox && isSupportedComboBox(option)) {
        const auto *comboBox = qstyleoption_cast<const QStyleOptionComboBox *>(option);

        drawInputField(comboBox, painter);

        if (comboBox->subControls.testFlag(SC_ComboBoxArrow)) {
            const auto arrowRect = subControlRect(CC_ComboBox, comboBox, SC_ComboBoxArrow, widget);

            drawFieldSubControlBackground(painter, arrowRect, comboBox, SC_ComboBoxArrow, isEnabled(comboBox));
            drawFieldArrow(painter, arrowRect, comboBox, Qt::DownArrow, isEnabled(comboBox));
        }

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

    if (qobject_cast<const QMenu *>(widget)) {
        switch (metric) {
        case PM_MenuHMargin:
        case PM_MenuVMargin:
            return menuPadding();

        case PM_MenuPanelWidth:
            return normalStrokeWidth();

        case PM_SmallIconSize:
            return menuIconSize();

        default:
            break;
        }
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

QRect NmcWidgetStyle::subElementRect(SubElement element, const QStyleOption *option, const QWidget *widget) const
{
    const auto rect = QProxyStyle::subElementRect(element, option, widget);

    if (!option || !NmcDesignTokens::isValid()) {
        return rect;
    }

    if (element == SE_LineEditContents && isSupportedLineEdit(widget)) {
        const auto horizontal = fieldHorizontalPadding();
        const auto vertical = fieldVerticalPadding();

        const auto contents = option->rect.adjusted(horizontal, vertical, -horizontal, -vertical);

        if (contents.isValid() && contents.height() >= option->fontMetrics.height()) {
            return contents;
        }
    }

    return rect;
}

QRect NmcWidgetStyle::subControlRect(ComplexControl control, const QStyleOptionComplex *option, SubControl subControl, const QWidget *widget) const
{
    if (!option || !NmcDesignTokens::isValid()) {
        return QProxyStyle::subControlRect(control, option, subControl, widget);
    }

    const auto rect = option->rect;
    const auto horizontal = fieldHorizontalPadding();
    const auto arrowWidth = qMin(fieldArrowAreaWidth(), rect.width() / 2);
    const auto inset = thickStrokeWidth();

    QRect result;

    if (control == CC_SpinBox && isSupportedSpinBox(option)) {
        const auto *spinBox = qstyleoption_cast<const QStyleOptionSpinBox *>(option);
        const bool hasButtons = spinBox->buttonSymbols != QAbstractSpinBox::NoButtons;
        const auto arrowArea = hasButtons ? arrowWidth : 0;

        const auto buttonsRect = QRect(rect.right() - arrowWidth + 1, rect.top() + inset, arrowWidth - inset, qMax(0, rect.height() - 2 * inset));
        const auto upperHeight = buttonsRect.height() / 2;

        switch (subControl) {
        case SC_SpinBoxFrame:
            return rect;

        case SC_SpinBoxEditField:
            result = rect.adjusted(horizontal, inset, -(arrowArea + (hasButtons ? 0 : horizontal)), -inset);
            break;

        case SC_SpinBoxUp:
            if (!hasButtons) {
                return {};
            }

            result = QRect(buttonsRect.left(), buttonsRect.top(), buttonsRect.width(), upperHeight);
            break;

        case SC_SpinBoxDown:
            if (!hasButtons) {
                return {};
            }

            result = QRect(buttonsRect.left(), buttonsRect.top() + upperHeight, buttonsRect.width(), buttonsRect.height() - upperHeight);
            break;

        default:
            return QProxyStyle::subControlRect(control, option, subControl, widget);
        }

        return visualRect(option->direction, rect, result);
    }

    if (control == CC_ComboBox && isSupportedComboBox(option)) {
        switch (subControl) {
        case SC_ComboBoxFrame:
            return rect;

        case SC_ComboBoxArrow:
            result = QRect(rect.right() - arrowWidth + 1, rect.top() + inset, arrowWidth - inset, qMax(0, rect.height() - 2 * inset));
            break;

        case SC_ComboBoxEditField:
            result = rect.adjusted(horizontal, inset, -arrowWidth, -inset);
            break;

        default:
            return QProxyStyle::subControlRect(control, option, subControl, widget);
        }

        return visualRect(option->direction, rect, result);
    }

    return QProxyStyle::subControlRect(control, option, subControl, widget);
}

QStyle::SubControl
NmcWidgetStyle::hitTestComplexControl(ComplexControl control, const QStyleOptionComplex *option, const QPoint &position, const QWidget *widget) const
{
    if (!option || !NmcDesignTokens::isValid()) {
        return QProxyStyle::hitTestComplexControl(control, option, position, widget);
    }

    if (control == CC_SpinBox && isSupportedSpinBox(option)) {
        for (const auto subControl : {SC_SpinBoxUp, SC_SpinBoxDown, SC_SpinBoxEditField, SC_SpinBoxFrame}) {
            if (option->subControls.testFlag(subControl) && subControlRect(control, option, subControl, widget).contains(position)) {
                return subControl;
            }
        }

        return SC_None;
    }

    if (control == CC_ComboBox && isSupportedComboBox(option)) {
        for (const auto subControl : {SC_ComboBoxArrow, SC_ComboBoxEditField, SC_ComboBoxFrame}) {
            if (option->subControls.testFlag(subControl) && subControlRect(control, option, subControl, widget).contains(position)) {
                return subControl;
            }
        }

        return SC_None;
    }

    return QProxyStyle::hitTestComplexControl(control, option, position, widget);
}

QSize NmcWidgetStyle::sizeFromContents(ContentsType type, const QStyleOption *option, const QSize &contentsSize, const QWidget *widget) const
{
    auto size = QProxyStyle::sizeFromContents(type, option, contentsSize, widget);

    if (!NmcDesignTokens::isValid()) {
        return size;
    }

    if (type == CT_MenuItem && qobject_cast<const QMenu *>(widget)) {
        const auto *menuItem = qstyleoption_cast<const QStyleOptionMenuItem *>(option);

        if (isSupportedMenuItem(menuItem)) {
            if (menuItem->menuItemType == QStyleOptionMenuItem::Separator) {
                return QSize(1, normalStrokeWidth() + 2 * menuPadding());
            }

            const auto shortcutIndex = menuItem->text.indexOf(QLatin1Char('\t'));
            const auto text = shortcutIndex >= 0 ? menuItem->text.left(shortcutIndex) : menuItem->text;

            auto font = menuItem->font;

            if (menuItem->menuItemType == QStyleOptionMenuItem::DefaultItem) {
                font.setBold(true);
            }

            const QFontMetrics metrics(font);
            const auto textWidth = metrics.size(Qt::TextSingleLine | Qt::TextShowMnemonic, text).width();
            const auto contentHeight = qMax(metrics.height(), menuIconSize());

            const auto width =
                textWidth + 2 * menuItemHorizontalPadding() + menuCheckColumnWidth(menuItem) + menuIconColumnWidth(menuItem) + menuArrowColumnWidth();

            const auto height = qMax(menuItemMinimumHeight(), contentHeight + 2 * menuItemVerticalPadding());

            return QSize(qMax(size.width(), width), height);
        }
    }

    if (type == CT_LineEdit && isSupportedLineEdit(widget)) {
        const auto contentHeight = option ? qMax(contentsSize.height(), option->fontMetrics.height()) : contentsSize.height();

        size.setHeight(qMax(size.height(), qMax(fieldMinimumHeight(), contentHeight + 2 * fieldVerticalPadding())));

        size.setWidth(qMax(size.width(), contentsSize.width() + 2 * fieldHorizontalPadding()));

        return size;
    }

    if (type == CT_SpinBox || type == CT_ComboBox) {
        const auto *complexOption = qstyleoption_cast<const QStyleOptionComplex *>(option);
        const bool supported = type == CT_SpinBox ? isSupportedSpinBox(complexOption) : isSupportedComboBox(complexOption);

        if (supported) {
            const auto contentHeight = qMax(contentsSize.height(), fieldContentHeight(option));

            size.setHeight(qMax(size.height(), qMax(fieldMinimumHeight(), contentHeight + 2 * fieldVerticalPadding())));

            auto arrowWidth = fieldArrowAreaWidth();

            if (type == CT_SpinBox) {
                const auto *spinBox = qstyleoption_cast<const QStyleOptionSpinBox *>(option);

                if (spinBox && spinBox->buttonSymbols == QAbstractSpinBox::NoButtons) {
                    arrowWidth = 0;
                }
            }

            size.setWidth(qMax(size.width(), contentsSize.width() + 2 * fieldHorizontalPadding() + arrowWidth));

            return size;
        }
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
