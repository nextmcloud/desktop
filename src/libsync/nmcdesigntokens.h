// SPDX-FileCopyrightText: 2026 T-Systems International
// SPDX-License-Identifier: GPL-2.0-or-later

#pragma once

#include "owncloudlib.h"

#include <QColor>
#include <QString>
#include <QVariantMap>

namespace OCC
{

class OWNCLOUDSYNC_EXPORT NmcDesignTokens final
{
public:
    NmcDesignTokens() = delete;

    [[nodiscard]] static const QVariantMap &colors(bool darkMode);

    [[nodiscard]] static const QVariantMap &metrics();

    [[nodiscard]] static QColor color(const QString &token, bool darkMode);

    [[nodiscard]] static qreal metric(const QString &token);

    [[nodiscard]] static bool isValid();
};

}
