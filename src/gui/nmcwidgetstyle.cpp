// SPDX-FileCopyrightText: 2026 T-Systems International
// SPDX-License-Identifier: GPL-2.0-or-later

#include "nmcwidgetstyle.h"

#include "nmcdesignpalette.h"
#include "nmcdesigntokens.h"
#include "nmcdesigntypography.h"
#include "theme.h"

#include <QAbstractItemView>
#include <QAbstractSpinBox>
#include <QAction>
#include <QApplication>
#include <QCheckBox>
#include <QColor>
#include <QComboBox>
#include <QFont>
#include <QFontMetrics>
#include <QIcon>
#include <QLineEdit>
#include <QLoggingCategory>
#include <QMenu>
#include <QPainter>
#include <QPainterPath>
#include <QPushButton>
#include <QRadioButton>
#include <QScrollBar>
#include <QStyleFactory>
#include <QStyleOption>
#include <QTimer>
#include <QToolButton>
#include <QToolTip>
#include <QVariant>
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

// Shared desktop geometry.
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
int scrollBarExtent()
{
    return odsMetric(QStringLiteral("sizingComponent6"), 12);
}
int scrollBarHandleWidth()
{
    return odsMetric(QStringLiteral("sizingComponent4"), 8);
}
int scrollBarMinimumLength()
{
    return odsMetric(QStringLiteral("sizingComponent12"), 32);
}
int progressBarHeight()
{
    return odsMetric(QStringLiteral("sizingComponent4"), 8);
}
int toolTipRadius()
{
    return odsMetric(QStringLiteral("radiusExtraSmall"), 6);
}
int toolTipPadding()
{
    return odsMetric(QStringLiteral("spacingComponent3"), 8);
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

bool isSupportedLineEdit(const QWidget *widget)
{
    const auto *lineEdit = qobject_cast<const QLineEdit *>(widget);
    if (!lineEdit || !lineEdit->hasFrame()) {
        return false;
    }
    for (auto *parent = lineEdit->parentWidget(); parent; parent = parent->parentWidget()) {
        if (qobject_cast<const QAbstractSpinBox *>(parent) || qobject_cast<const QComboBox *>(parent)) {
            return false;
        }
    }
    return true;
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

bool isSupportedPushButton(const QStyleOptionButton *option)
{
    return option && !option->features.testFlag(QStyleOptionButton::Flat) && !option->features.testFlag(QStyleOptionButton::HasMenu)
        && !option->features.testFlag(QStyleOptionButton::CommandLinkButton);
}

bool isSupportedToolButton(const QStyleOptionToolButton *option)
{
    return option && !option->features.testFlag(QStyleOptionToolButton::MenuButtonPopup) && !option->features.testFlag(QStyleOptionToolButton::HasMenu)
        && option->arrowType == Qt::NoArrow && !option->icon.isNull() && option->text.isEmpty();
}

bool isSupportedMenuItem(const QStyleOptionMenuItem *option)
{
    return option
        && (option->menuItemType == QStyleOptionMenuItem::Normal || option->menuItemType == QStyleOptionMenuItem::DefaultItem
            || option->menuItemType == QStyleOptionMenuItem::SubMenu
            || (option->menuItemType == QStyleOptionMenuItem::Separator && option->text.isEmpty() && option->icon.isNull()));
}

bool isSupportedProgressBar(const QStyleOptionProgressBar *option)
{
    return option && !option->textVisible && option->maximum > option->minimum;
}

QPalette itemViewPalette(const QPalette &basePalette)
{
    auto palette = basePalette;
    const auto background = odsColor(QStringLiteral("coloursShadesAccentsAccentSubtle"), palette.color(QPalette::Highlight));
    const auto text = odsColor(QStringLiteral("coloursShadesAccentsTextOnAccentSubtle"), palette.color(QPalette::HighlightedText));
    for (const auto group : {QPalette::Active, QPalette::Inactive}) {
        palette.setColor(group, QPalette::Highlight, background);
        palette.setColor(group, QPalette::HighlightedText, text);
    }
    return palette;
}

qreal pillButtonRadius(const QRectF &rect)
{
    return qMax(0.0, qMin(qreal(odsMetric(QStringLiteral("radiusFull"), 999)), qMin(rect.width(), rect.height()) / 2.0));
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

QColor focusColor(const QStyleOption *option)
{
    return odsColor(QStringLiteral("coloursInteractionStatesFocusFocus"), option->palette.color(QPalette::WindowText));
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

QColor disabledTextColor(const QStyleOption *option)
{
    return odsColor(QStringLiteral("coloursInteractionStatesDisabledTextDisabled"), option->palette.color(QPalette::Disabled, QPalette::Text));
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
    if (isFocused(option)) {
        return odsColor(QStringLiteral("coloursInteractionStatesFocusStrokeActive"), focusColor(option));
    }
    return strokeColor(option);
}

// Shared painting helpers.
void drawRoundedSurface(QPainter *painter, const QRectF &rect, qreal radius, const QColor &background, const QColor &border = Qt::transparent, int stroke = 0)
{
    if (!rect.isValid()) {
        return;
    }
    painter->save();
    painter->setRenderHint(QPainter::Antialiasing, true);
    painter->setBrush(background);
    painter->setPen(stroke > 0 ? QPen(border, stroke) : QPen(Qt::NoPen));
    painter->drawRoundedRect(rect, radius, radius);
    painter->restore();
}

// Tooltip rendering and palette synchronization.
void applyToolTipPalette()
{
    auto palette = QToolTip::palette();
    const auto background = odsColor(QStringLiteral("coloursBasicText"), palette.color(QPalette::Inactive, QPalette::ToolTipBase));
    const auto foreground = odsColor(QStringLiteral("coloursBasicBackground"), palette.color(QPalette::Inactive, QPalette::ToolTipText));
    palette.setColor(QPalette::ToolTipBase, background);
    palette.setColor(QPalette::ToolTipText, foreground);
    QToolTip::setPalette(palette);
}

void applyToolTipFont()
{
    QToolTip::setFont(NmcDesignTypography::font(QStringLiteral("body-s-regular"), QApplication::font()));
}

void drawToolTipPanel(const QStyleOption *option, QPainter *painter)
{
    const auto background = odsColor(QStringLiteral("coloursBasicText"), option->palette.color(QPalette::Inactive, QPalette::ToolTipBase));
    drawRoundedSurface(painter, QRectF(option->rect), toolTipRadius(), background);
}

void drawFocusOutline(QPainter *painter, const QRectF &rect, qreal radius, const QStyleOption *option)
{
    const auto width = thickStrokeWidth();
    const auto inset = width / 2.0;
    drawRoundedSurface(painter, rect.adjusted(inset, inset, -inset, -inset), radius, Qt::transparent, focusColor(option), width);
}

void drawInputField(const QStyleOption *option, QPainter *painter)
{
    const auto width = isFocused(option) ? thickStrokeWidth() : normalStrokeWidth();
    const auto inset = width / 2.0;
    drawRoundedSurface(painter,
                       QRectF(option->rect).adjusted(inset, inset, -inset, -inset),
                       controlRadius(),
                       fieldBackgroundColor(option),
                       fieldBorderColor(option),
                       width);
}

void drawChevron(QPainter *painter, const QRect &rect, const QColor &color, Qt::ArrowType arrow)
{
    if (!rect.isValid()) {
        return;
    }
    const auto center = QRectF(rect).center();
    const auto size = qMin(fieldArrowSize(), qMin(rect.width(), rect.height()));
    const auto halfWidth = size * 0.28;
    const auto halfHeight = size * 0.15;
    QPainterPath path;
    path.moveTo(-halfWidth, -halfHeight);
    path.lineTo(0, halfHeight);
    path.lineTo(halfWidth, -halfHeight);

    painter->save();
    painter->setRenderHint(QPainter::Antialiasing, true);
    painter->translate(center);
    if (arrow == Qt::UpArrow) {
        painter->rotate(180);
    } else if (arrow == Qt::LeftArrow) {
        painter->rotate(90);
    } else if (arrow == Qt::RightArrow) {
        painter->rotate(-90);
    }
    painter->setBrush(Qt::NoBrush);
    painter->setPen(QPen(color, thickStrokeWidth(), Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
    painter->drawPath(path);
    painter->restore();
}

void drawFieldArrow(QPainter *painter, const QRect &rect, const QStyleOption *option, Qt::ArrowType arrow, bool enabled)
{
    const auto color = enabled ? odsColor(QStringLiteral("coloursBasicText"), option->palette.color(QPalette::Text)) : disabledTextColor(option);
    drawChevron(painter, rect, color, arrow);
}

void drawFieldSubControlBackground(QPainter *painter, const QRect &rect, const QStyleOptionComplex *option, QStyle::SubControl subControl, bool enabled)
{
    if (!enabled || !option->activeSubControls.testFlag(subControl) || (!isHovered(option) && !isPressed(option))) {
        return;
    }
    const auto color = isPressed(option) ? odsColor(QStringLiteral("coloursInteractionStatesPressedBackgroundPressed"), option->palette.color(QPalette::Button))
                                         : odsColor(QStringLiteral("coloursInteractionStatesHoverBackgroundHover"), option->palette.color(QPalette::Button));
    drawRoundedSurface(painter, QRectF(rect).adjusted(2, 2, -2, -2), indicatorRadius(), color);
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

QColor buttonTextColor(const QStyleOptionButton *option, ButtonVariant variant)
{
    if (!isEnabled(option)) {
        return variant == ButtonVariant::Primary ? textOnAccentColor(option) : disabledTextColor(option);
    }
    const auto fallback = option->palette.color(QPalette::ButtonText);
    if (variant == ButtonVariant::Primary) {
        return textOnAccentColor(option);
    }
    if (variant == ButtonVariant::Destructive) {
        return Qt::white;
    }
    if (variant == ButtonVariant::Tertiary) {
        if (isPressed(option)) {
            return odsColor(QStringLiteral("coloursInteractionStatesPressedTextPressed"), fallback);
        }
        if (isHovered(option)) {
            return odsColor(QStringLiteral("coloursInteractionStatesHoverTextHover"), fallback);
        }
    }
    return odsColor(QStringLiteral("coloursBasicText"), fallback);
}

void secondaryButtonColors(const QStyleOption *option, QColor &background, QColor &border, bool checked = false)
{
    const auto fallback = option->palette.color(QPalette::WindowText);
    border = odsColor(QStringLiteral("coloursBasicStroke"), fallback);
    if (!isEnabled(option)) {
        border = odsColor(QStringLiteral("coloursInteractionStatesDisabledStrokeDisabled"), option->palette.color(QPalette::Disabled, QPalette::Mid));
    } else if (isPressed(option) || checked) {
        background = odsColor(QStringLiteral("coloursInteractionStatesPressedBackgroundPressed"), option->palette.color(QPalette::Button));
        border = odsColor(QStringLiteral("coloursInteractionStatesPressedStrokePressed"), border);
    } else if (isHovered(option)) {
        background = odsColor(QStringLiteral("coloursInteractionStatesHoverBackgroundHover"), option->palette.color(QPalette::Button));
        border = odsColor(QStringLiteral("coloursInteractionStatesHoverStrokeHover"), border);
    }
}

void drawPillSurface(const QStyleOption *option, QPainter *painter, const QColor &background, const QColor &border)
{
    const auto width = normalStrokeWidth();
    const auto inset = width / 2.0;
    auto rect = QRectF(option->rect).adjusted(inset, inset, -inset, -inset);
    if (isFocused(option)) {
        rect.adjust(3, 3, -3, -3);
    }
    drawRoundedSurface(painter, rect, pillButtonRadius(rect), background, border, width);
    if (isFocused(option)) {
        const auto focusRect = QRectF(option->rect);
        drawFocusOutline(painter, focusRect, pillButtonRadius(focusRect), option);
    }
}

void drawPushButtonBackground(const QStyleOptionButton *option, QPainter *painter, ButtonVariant variant)
{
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
        if (isHovered(option) || isPressed(option)) {
            background = backgroundColor(option);
        }
        break;
    case ButtonVariant::Secondary:
        secondaryButtonColors(option, background, border);
        break;
    }
    drawPillSurface(option, painter, background, border);
}

void drawCheckBoxIndicator(const QStyleOption *option, QPainter *painter)
{
    const bool partiallyChecked = option->state.testFlag(QStyle::State_NoChange);
    const bool selected = isChecked(option) || partiallyChecked;
    const auto width = normalStrokeWidth();
    const auto inset = width / 2.0 + 1.0;
    const auto rect = QRectF(option->rect).adjusted(inset, inset, -inset, -inset);
    if (!rect.isValid()) {
        return;
    }
    const auto radius = qMin(qreal(indicatorRadius()), rect.width() / 4.0);
    const auto background = selected ? accentColor(option) : backgroundColor(option);
    drawRoundedSurface(painter, rect, radius, background, selected ? background : strokeColor(option), width);
    if (!selected) {
        return;
    }
    painter->save();
    painter->setRenderHint(QPainter::Antialiasing, true);
    painter->setBrush(Qt::NoBrush);
    painter->setPen(QPen(textOnAccentColor(option), thickStrokeWidth(), Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
    if (partiallyChecked) {
        const auto y = rect.center().y();
        painter->drawLine(QPointF(rect.left() + rect.width() * 0.25, y), QPointF(rect.right() - rect.width() * 0.25, y));
    } else {
        QPainterPath path;
        path.moveTo(rect.left() + rect.width() * 0.22, rect.top() + rect.height() * 0.52);
        path.lineTo(rect.left() + rect.width() * 0.42, rect.top() + rect.height() * 0.72);
        path.lineTo(rect.left() + rect.width() * 0.78, rect.top() + rect.height() * 0.28);
        painter->drawPath(path);
    }
    painter->restore();
}

void drawRadioButtonIndicator(const QStyleOption *option, QPainter *painter)
{
    const auto width = thickStrokeWidth();
    const auto inset = width / 2.0 + 1.0;
    const auto rect = QRectF(option->rect).adjusted(inset, inset, -inset, -inset);
    if (!rect.isValid()) {
        return;
    }
    const auto checked = isChecked(option);
    painter->save();
    painter->setRenderHint(QPainter::Antialiasing, true);
    painter->setBrush(backgroundColor(option));
    painter->setPen(QPen(checked ? accentColor(option) : strokeColor(option), width));
    painter->drawEllipse(rect);
    if (checked) {
        const auto radius = qMin(rect.width(), rect.height()) * 0.28;
        painter->setPen(Qt::NoPen);
        painter->setBrush(accentColor(option));
        painter->drawEllipse(rect.center(), radius, radius);
    }
    painter->restore();
}

// Menu rendering.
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
        return disabledTextColor(option);
    }
    if (isPressed(option) || option->state.testFlag(QStyle::State_Selected)) {
        return odsColor(QStringLiteral("coloursShadesAccentsTextOnAccentSubtle"), option->palette.color(QPalette::HighlightedText));
    }
    return odsColor(QStringLiteral("coloursBasicText"), option->palette.color(QPalette::Text));
}

void drawMenuPanel(const QStyleOption *option, QPainter *painter)
{
    const auto width = normalStrokeWidth();
    const auto inset = width / 2.0;
    const auto background = odsColor(QStringLiteral("coloursBasicBackground"), option->palette.color(QPalette::Window));
    drawRoundedSurface(painter, QRectF(option->rect).adjusted(inset, inset, -inset, -inset), controlRadius(), background, menuBorderColor(option), width);
}

void drawMenuSeparator(const QStyleOptionMenuItem *option, QPainter *painter)
{
    const auto padding = menuItemHorizontalPadding();
    if (option->rect.width() <= 2 * padding) {
        return;
    }
    const auto y = QRectF(option->rect).center().y();
    painter->save();
    painter->setPen(QPen(menuBorderColor(option), normalStrokeWidth()));
    painter->drawLine(QPointF(option->rect.left() + padding, y), QPointF(option->rect.right() - padding, y));
    painter->restore();
}

void drawMenuCheckMark(QPainter *painter, const QRect &rect, const QColor &color, bool exclusive)
{
    const auto area = QRectF(rect);
    painter->save();
    painter->setRenderHint(QPainter::Antialiasing, true);
    if (exclusive) {
        const auto radius = qMin(area.width(), area.height()) * 0.22;
        painter->setPen(Qt::NoPen);
        painter->setBrush(color);
        painter->drawEllipse(area.center(), radius, radius);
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

QFont menuItemFont(const QStyleOptionMenuItem *option)
{
    auto font = option->font;
    if (option->menuItemType == QStyleOptionMenuItem::DefaultItem) {
        font.setBold(true);
    }
    return font;
}

void drawMenuItem(const QStyle *style, const QStyleOptionMenuItem *item, QPainter *painter, const QWidget *widget)
{
    if (item->menuItemType == QStyleOptionMenuItem::Separator) {
        drawMenuSeparator(item, painter);
        return;
    }
    const auto background = menuItemBackgroundColor(item);
    if (background.alpha() > 0) {
        drawRoundedSurface(painter, QRectF(item->rect), indicatorRadius(), background);
    }
    painter->save();
    painter->setClipRect(item->rect, Qt::IntersectClip);
    const auto foreground = menuItemTextColor(item);
    const auto rect = item->rect;
    const auto padding = menuItemHorizontalPadding();
    const auto iconSize = menuIconSize();
    const auto checkWidth = menuCheckColumnWidth(item);
    const auto iconWidth = menuIconColumnWidth(item);
    const auto shortcutWidth = menuShortcutColumnWidth(item);
    const auto centerY = rect.top() + (rect.height() - iconSize) / 2;
    auto x = rect.left() + padding;
    const auto visual = [&](const QRect &area) {
        return QStyle::visualRect(item->direction, rect, area);
    };

    if (checkWidth > 0) {
        if (item->checked && item->checkType != QStyleOptionMenuItem::NotCheckable) {
            drawMenuCheckMark(painter, visual(QRect(x, centerY, iconSize, iconSize)), foreground, item->checkType == QStyleOptionMenuItem::Exclusive);
        }
        x += checkWidth;
    }
    if (iconWidth > 0) {
        if (!item->icon.isNull()) {
            const auto mode = isEnabled(item) ? QIcon::Normal : QIcon::Disabled;
            const auto state = item->checked ? QIcon::On : QIcon::Off;
            item->icon.paint(painter, visual(QRect(x, centerY, iconSize, iconSize)), Qt::AlignCenter, mode, state);
        }
        x += iconWidth;
    }

    const auto shortcutIndex = item->text.indexOf(QLatin1Char('\t'));
    const auto text = shortcutIndex >= 0 ? item->text.left(shortcutIndex) : item->text;
    const auto shortcut = shortcutIndex >= 0 ? item->text.mid(shortcutIndex + 1) : QString();
    const auto contentRight = rect.right() + 1 - padding - menuArrowColumnWidth();
    const auto textWidth = qMax(0, contentRight - shortcutWidth - x);
    const auto font = menuItemFont(item);
    painter->setFont(font);
    painter->setPen(foreground);
    auto flags = int(QStyle::visualAlignment(item->direction, Qt::AlignLeft | Qt::AlignVCenter)) | Qt::TextSingleLine | Qt::TextShowMnemonic;
    if (!style->styleHint(QStyle::SH_UnderlineShortcut, item, widget)) {
        flags |= Qt::TextHideMnemonic;
    }
    const auto elided = QFontMetrics(font).elidedText(text, Qt::ElideRight, textWidth, Qt::TextShowMnemonic);
    painter->drawText(visual(QRect(x, rect.top() + 1, textWidth, rect.height())), flags, elided);
    if (!shortcut.isEmpty() && shortcutWidth > 0) {
        painter->setFont(item->font);
        const QRect shortcutRect(contentRight - shortcutWidth + menuItemSpacing(), rect.top() + 1, qMax(0, shortcutWidth - menuItemSpacing()), rect.height());
        const auto alignment = QStyle::visualAlignment(item->direction, Qt::AlignRight | Qt::AlignVCenter);
        painter->drawText(visual(shortcutRect), int(alignment) | Qt::TextSingleLine, shortcut);
    }
    if (item->menuItemType == QStyleOptionMenuItem::SubMenu) {
        const QRect arrowRect(rect.right() + 1 - padding - iconSize, centerY, iconSize, iconSize);
        drawChevron(painter, visual(arrowRect), foreground, item->direction == Qt::RightToLeft ? Qt::LeftArrow : Qt::RightArrow);
    }
    painter->restore();
}

// Scroll and progress rendering.
QColor scrollBarHandleColor(const QStyleOptionSlider *option)
{
    if (!isEnabled(option)) {
        return odsColor(QStringLiteral("coloursInteractionStatesDisabledStrokeDisabled"), option->palette.color(QPalette::Disabled, QPalette::Mid));
    }
    if (option->activeSubControls.testFlag(QStyle::SC_ScrollBarSlider)) {
        if (isPressed(option)) {
            return odsColor(QStringLiteral("coloursBasicText"), option->palette.color(QPalette::Text));
        }
        if (isHovered(option)) {
            return odsColor(QStringLiteral("coloursBasicTextRecessive"), option->palette.color(QPalette::WindowText));
        }
    }
    return odsColor(QStringLiteral("coloursBasicStrokeSubtle"), option->palette.color(QPalette::Mid));
}

QRectF centeredTrack(const QRect &area, bool horizontal, int thickness)
{
    const QRectF rect(area);
    if (horizontal) {
        const auto height = qMin(qreal(thickness), rect.height());
        return QRectF(rect.left(), rect.center().y() - height / 2, rect.width(), height);
    }
    const auto width = qMin(qreal(thickness), rect.width());
    return QRectF(rect.center().x() - width / 2, rect.top(), width, rect.height());
}

void drawScrollBarHandle(const QStyleOptionSlider *option, QPainter *painter, const QRect &sliderRect)
{
    if (!sliderRect.isValid() || option->minimum == option->maximum) {
        return;
    }
    const auto rect = centeredTrack(sliderRect, option->orientation == Qt::Horizontal, scrollBarHandleWidth());
    drawRoundedSurface(painter, rect, pillButtonRadius(rect), scrollBarHandleColor(option));
}

void drawProgressBar(const QStyleOptionProgressBar *option, QPainter *painter)
{
    const bool horizontal = option->state.testFlag(QStyle::State_Horizontal);
    const auto rect = centeredTrack(option->rect, horizontal, progressBarHeight());
    if (!rect.isValid()) {
        return;
    }
    const auto range = qreal(option->maximum) - qreal(option->minimum);
    const auto progress = qBound(0.0, (qreal(option->progress) - qreal(option->minimum)) / range, 1.0);
    const auto background = odsColor(QStringLiteral("coloursInteractionStatesDisabledBackgroundDisabled"), option->palette.color(QPalette::Midlight));
    const auto foreground = isEnabled(option)
        ? odsColor(QStringLiteral("coloursBasicAccent"), option->palette.color(QPalette::Highlight))
        : odsColor(QStringLiteral("coloursInteractionStatesDisabledAccentDisabled"), option->palette.color(QPalette::Disabled, QPalette::Highlight));
    drawRoundedSurface(painter, rect, pillButtonRadius(rect), background);
    if (progress <= 0) {
        return;
    }
    auto fill = rect;
    if (horizontal) {
        fill.setWidth(rect.width() * progress);
        if ((option->direction == Qt::RightToLeft) != option->invertedAppearance) {
            fill.moveRight(rect.right());
        }
    } else {
        fill.setHeight(rect.height() * progress);
        if (!option->invertedAppearance) {
            fill.moveBottom(rect.bottom());
        }
    }
    painter->save();
    QPainterPath clip;
    clip.addRoundedRect(rect, pillButtonRadius(rect), pillButtonRadius(rect));
    painter->setClipPath(clip, Qt::IntersectClip);
    drawRoundedSurface(painter, fill, pillButtonRadius(fill), foreground);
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
    const auto basePalette = QApplication::palette();
    QApplication::setStyle(new NmcWidgetStyle(baseStyle));
    QApplication::setPalette(NmcDesignPalette::create(basePalette, Theme::instance()->darkMode()));
    if (NmcDesignTokens::isValid()) {
        applyToolTipPalette();
        applyToolTipFont();
        // Reapply after startup font and palette initialization has completed.
        QTimer::singleShot(0, qApp, [] {
            applyToolTipPalette();
            applyToolTipFont();
        });
        QObject::connect(
            Theme::instance(),
            &Theme::darkModeChanged,
            qApp,
            [] {
                applyToolTipPalette();
            },
            Qt::QueuedConnection);
    }
    qCInfo(lcNmcWidgetStyle) << "Installed ODS widget style" << "base style:" << baseStyleName;
}

void NmcWidgetStyle::polish(QWidget *widget)
{
    if (!widget) {
        return;
    }
    QProxyStyle::polish(widget);
    if (!NmcDesignTokens::isValid()) {
        return;
    }
    const auto *spinBox = qobject_cast<const QAbstractSpinBox *>(widget);
    const auto *comboBox = qobject_cast<const QComboBox *>(widget);
    if (qobject_cast<QPushButton *>(widget) || qobject_cast<QCheckBox *>(widget) || qobject_cast<QRadioButton *>(widget) || qobject_cast<QToolButton *>(widget)
        || isSupportedLineEdit(widget) || spinBox || comboBox || qobject_cast<QScrollBar *>(widget)) {
        widget->setAttribute(Qt::WA_Hover, true);
    }
    if (auto *view = qobject_cast<QAbstractItemView *>(widget)) {
        if (view->viewport()) {
            view->viewport()->setAttribute(Qt::WA_Hover, true);
        }
    }
#ifdef Q_OS_MACOS
    if (isSupportedLineEdit(widget) || isEmbeddedFieldEditor(widget) || (spinBox && spinBox->hasFrame()) || (comboBox && comboBox->hasFrame())) {
        widget->setAttribute(Qt::WA_MacShowFocusRect, false);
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
    if (element == CE_ProgressBar) {
        const auto *progressBar = qstyleoption_cast<const QStyleOptionProgressBar *>(option);
        if (isSupportedProgressBar(progressBar)) {
            drawProgressBar(progressBar, painter);
            return;
        }
    }
    if (qobject_cast<const QMenu *>(widget)) {
        if (element == CE_MenuItem) {
            const auto *item = qstyleoption_cast<const QStyleOptionMenuItem *>(option);
            if (isSupportedMenuItem(item)) {
                drawMenuItem(this, item, painter, widget);
                return;
            }
        } else if (element == CE_MenuEmptyArea) {
            return;
        }
    }
    if (element == CE_ItemViewItem) {
        if (const auto *item = qstyleoption_cast<const QStyleOptionViewItem *>(option)) {
            auto itemOption = *item;
            itemOption.palette = itemViewPalette(item->palette);
            QProxyStyle::drawControl(element, &itemOption, painter, widget);
            return;
        }
    }
    if (element == CE_ComboBoxLabel) {
        const auto *comboBox = qstyleoption_cast<const QStyleOptionComboBox *>(option);
        if (isSupportedComboBox(comboBox) && !comboBox->editable) {
            auto textRect = subControlRect(CC_ComboBox, comboBox, SC_ComboBoxEditField, widget);
            if (!textRect.isValid()) {
                return;
            }
            painter->save();
            painter->setClipRect(textRect, Qt::IntersectClip);
            if (!comboBox->currentIcon.isNull()) {
                const auto iconSize = comboBox->iconSize.boundedTo(textRect.size());
                const auto spacing = fieldVerticalPadding();
                const bool rtl = comboBox->direction == Qt::RightToLeft;
                const QRect logicalIconRect(textRect.left(), textRect.top() + (textRect.height() - iconSize.height()) / 2, iconSize.width(), iconSize.height());
                comboBox->currentIcon.paint(painter,
                                            visualRect(comboBox->direction, textRect, logicalIconRect),
                                            Qt::AlignCenter,
                                            isEnabled(comboBox) ? QIcon::Normal : QIcon::Disabled);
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
            const auto color = buttonTextColor(button, variant);
            labelOption.palette.setColor(QPalette::ButtonText, color);
            labelOption.palette.setColor(QPalette::WindowText, color);
            QProxyStyle::drawControl(CE_PushButtonLabel, &labelOption, painter, widget);
            return;
        }
    }
    QProxyStyle::drawControl(element, option, painter, widget);
}

void NmcWidgetStyle::drawPrimitive(PrimitiveElement element, const QStyleOption *option, QPainter *painter, const QWidget *widget) const
{
    if (!option || !painter) {
        return;
    }
    if (!NmcDesignTokens::isValid()) {
        QProxyStyle::drawPrimitive(element, option, painter, widget);
        return;
    }
    switch (element) {
    case PE_PanelItemViewItem:
    case PE_PanelItemViewRow:
        if (const auto *item = qstyleoption_cast<const QStyleOptionViewItem *>(option)) {
            auto itemOption = *item;
            itemOption.palette = itemViewPalette(item->palette);
            QProxyStyle::drawPrimitive(element, &itemOption, painter, widget);
            return;
        }
        break;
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
    case PE_PanelTipLabel:
        drawToolTipPanel(option, painter);
        return;
    case PE_PanelMenu:
        if (qobject_cast<const QMenu *>(widget)) {
            drawMenuPanel(option, painter);
            return;
        }
        break;
    case PE_FrameMenu:
        if (qobject_cast<const QMenu *>(widget)) {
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
    if (control == CC_ScrollBar && qobject_cast<const QScrollBar *>(widget)) {
        if (const auto *scrollBar = qstyleoption_cast<const QStyleOptionSlider *>(option)) {
            const auto sliderRect = subControlRect(control, scrollBar, SC_ScrollBarSlider, widget);
            auto backgroundOption = *scrollBar;
            backgroundOption.subControls.setFlag(SC_ScrollBarSlider, false);
            QProxyStyle::drawComplexControl(control, &backgroundOption, painter, widget);
            if (scrollBar->subControls.testFlag(SC_ScrollBarSlider)) {
                drawScrollBarHandle(scrollBar, painter, sliderRect);
            }
            return;
        }
    }
    if (control == CC_SpinBox && isSupportedSpinBox(option)) {
        const auto *spinBox = qstyleoption_cast<const QStyleOptionSpinBox *>(option);
        drawInputField(spinBox, painter);
        if (spinBox->buttonSymbols != QAbstractSpinBox::NoButtons) {
            const auto drawStep = [&](SubControl subControl, bool enabled, Qt::ArrowType arrow) {
                if (!spinBox->subControls.testFlag(subControl)) {
                    return;
                }
                const auto rect = subControlRect(control, spinBox, subControl, widget);
                if (!rect.isValid()) {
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
            drawStep(SC_SpinBoxUp, isEnabled(spinBox) && spinBox->stepEnabled.testFlag(QAbstractSpinBox::StepUpEnabled), Qt::UpArrow);
            drawStep(SC_SpinBoxDown, isEnabled(spinBox) && spinBox->stepEnabled.testFlag(QAbstractSpinBox::StepDownEnabled), Qt::DownArrow);
        }
        return;
    }
    if (control == CC_ComboBox && isSupportedComboBox(option)) {
        const auto *comboBox = qstyleoption_cast<const QStyleOptionComboBox *>(option);
        drawInputField(comboBox, painter);
        if (comboBox->subControls.testFlag(SC_ComboBoxArrow)) {
            const auto rect = subControlRect(control, comboBox, SC_ComboBoxArrow, widget);
            drawFieldSubControlBackground(painter, rect, comboBox, SC_ComboBoxArrow, isEnabled(comboBox));
            drawFieldArrow(painter, rect, comboBox, Qt::DownArrow, isEnabled(comboBox));
        }
        return;
    }
    if (control == CC_ToolButton) {
        const auto *button = qstyleoption_cast<const QStyleOptionToolButton *>(option);
        if (isSupportedToolButton(button)) {
            QColor background = Qt::transparent;
            QColor border = Qt::transparent;
            secondaryButtonColors(button, background, border, isChecked(button));
            drawPillSurface(button, painter, background, border);
            auto labelOption = *button;
            labelOption.rect = subControlRect(control, button, SC_ToolButton, widget);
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
    if (qobject_cast<const QScrollBar *>(widget)) {
        switch (metric) {
        case PM_ScrollBarExtent:
            return scrollBarExtent();
        case PM_ScrollBarSliderMin:
            return scrollBarMinimumLength();
        default:
            break;
        }
    }
    switch (metric) {
    case PM_ToolTipLabelFrameWidth:
        return qMax(0, toolTipPadding() - 1);
    case PM_IndicatorWidth:
    case PM_IndicatorHeight:
    case PM_ExclusiveIndicatorWidth:
    case PM_ExclusiveIndicatorHeight:
        return odsMetric(QStringLiteral("sizingComponent8"), 20);
    case PM_CheckBoxLabelSpacing:
    case PM_RadioButtonLabelSpacing:
        return fieldVerticalPadding();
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
    const auto horizontal = qMin(fieldHorizontalPadding(), qMax(0, rect.width() / 4));
    const auto arrowWidth = qMin(fieldArrowAreaWidth(), qMax(0, rect.width() / 2));
    const auto inset = thickStrokeWidth();
    const QRect buttonsRect(rect.right() - arrowWidth + 1, rect.top() + inset, qMax(0, arrowWidth - inset), qMax(0, rect.height() - 2 * inset));
    QRect result;
    if (control == CC_SpinBox && isSupportedSpinBox(option)) {
        const auto *spinBox = qstyleoption_cast<const QStyleOptionSpinBox *>(option);
        const bool hasButtons = spinBox->buttonSymbols != QAbstractSpinBox::NoButtons;
        const auto upperHeight = buttonsRect.height() / 2;
        switch (subControl) {
        case SC_SpinBoxFrame:
            return rect;
        case SC_SpinBoxEditField:
            result = rect.adjusted(horizontal, inset, -(hasButtons ? arrowWidth : horizontal), -inset);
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
            result = buttonsRect;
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
    const auto contains = [&](SubControl subControl) {
        return option->subControls.testFlag(subControl) && subControlRect(control, option, subControl, widget).contains(position);
    };
    if (control == CC_SpinBox && isSupportedSpinBox(option)) {
        for (const auto subControl : {SC_SpinBoxUp, SC_SpinBoxDown, SC_SpinBoxEditField, SC_SpinBoxFrame}) {
            if (contains(subControl)) {
                return subControl;
            }
        }
        return SC_None;
    }
    if (control == CC_ComboBox && isSupportedComboBox(option)) {
        for (const auto subControl : {SC_ComboBoxArrow, SC_ComboBoxEditField, SC_ComboBoxFrame}) {
            if (contains(subControl)) {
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
    if (type == CT_ProgressBar) {
        const auto *progressBar = qstyleoption_cast<const QStyleOptionProgressBar *>(option);
        if (isSupportedProgressBar(progressBar)) {
            if (progressBar->state.testFlag(State_Horizontal)) {
                size.setHeight(progressBarHeight());
            } else {
                size.setWidth(progressBarHeight());
            }
            return size;
        }
    }
    if (type == CT_MenuItem && qobject_cast<const QMenu *>(widget)) {
        const auto *item = qstyleoption_cast<const QStyleOptionMenuItem *>(option);
        if (isSupportedMenuItem(item)) {
            if (item->menuItemType == QStyleOptionMenuItem::Separator) {
                return QSize(1, normalStrokeWidth() + 2 * menuPadding());
            }
            const auto shortcutIndex = item->text.indexOf(QLatin1Char('\t'));
            const auto text = shortcutIndex >= 0 ? item->text.left(shortcutIndex) : item->text;
            const QFontMetrics metrics(menuItemFont(item));
            const auto textWidth = metrics.size(Qt::TextSingleLine | Qt::TextShowMnemonic, text).width();
            const auto width = textWidth + 2 * menuItemHorizontalPadding() + menuCheckColumnWidth(item) + menuIconColumnWidth(item) + menuArrowColumnWidth();
            const auto height = qMax(menuItemMinimumHeight(), qMax(metrics.height(), menuIconSize()) + 2 * menuItemVerticalPadding());
            // QMenu adds the shared shortcut width after measuring its actions.
            const auto *menu = qobject_cast<const QMenu *>(widget);
            bool hasShortcuts = item->reservedShortcutWidth > 0 || shortcutIndex >= 0;
            if (!hasShortcuts) {
                for (const auto *action : menu->actions()) {
                    if (action->isVisible() && (action->text().contains(QLatin1Char('\t')) || !action->shortcut().isEmpty())) {
                        hasShortcuts = true;
                        break;
                    }
                }
            }
            const auto shortcutGap = hasShortcuts ? 2 * menuItemSpacing() : 0;
            return QSize(qMax(size.width(), width + shortcutGap), height);
        }
    }
    const auto *complexOption = qstyleoption_cast<const QStyleOptionComplex *>(option);
    const bool lineEdit = type == CT_LineEdit && isSupportedLineEdit(widget);
    const bool spinBox = type == CT_SpinBox && isSupportedSpinBox(complexOption);
    const bool comboBox = type == CT_ComboBox && isSupportedComboBox(complexOption);
    if (lineEdit || spinBox || comboBox) {
        const auto contentHeight = qMax(contentsSize.height(), option ? option->fontMetrics.height() : 0);
        auto arrowWidth = lineEdit ? 0 : fieldArrowAreaWidth();
        if (spinBox && qstyleoption_cast<const QStyleOptionSpinBox *>(option)->buttonSymbols == QAbstractSpinBox::NoButtons) {
            arrowWidth = 0;
        }
        size.setHeight(qMax(size.height(), qMax(fieldMinimumHeight(), contentHeight + 2 * fieldVerticalPadding())));
        size.setWidth(qMax(size.width(), contentsSize.width() + 2 * fieldHorizontalPadding() + arrowWidth));
        return size;
    }
    if (type == CT_ToolButton && isSupportedToolButton(qstyleoption_cast<const QStyleOptionToolButton *>(option))) {
        const auto side = qMax(fieldMinimumHeight(), qMax(size.width(), size.height()));
        return QSize(side, side);
    }
    if (type == CT_PushButton) {
        const auto *button = qstyleoption_cast<const QStyleOptionButton *>(option);
        if (isSupportedPushButton(button)) {
            const auto contentHeight = qMax(contentsSize.height(), button->fontMetrics.height());
            size.setHeight(qMax(size.height(), qMax(fieldMinimumHeight(), contentHeight + 2 * fieldVerticalPadding())));
            if (button->text.isEmpty() && !button->icon.isNull()) {
                const auto side = qMax(size.width(), size.height());
                return QSize(side, side);
            }
            size.setWidth(qMax(size.width(), contentsSize.width() + 2 * odsMetric(QStringLiteral("spacingComponent6"), 20)));
        }
    }
    return size;
}

} // namespace OCC
