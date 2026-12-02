
// SPDX-FileCopyrightText: 2026 T-Systems International
// SPDX-License-Identifier: GPL-2.0-or-later

#pragma once

#include "owncloudlib.h"

#include <QFont>
#include <QString>

namespace OCC
{

class OWNCLOUDSYNC_EXPORT NmcDesignTypography final
{
public:
    NmcDesignTypography() = delete;

    [[nodiscard]] static bool initialize();

    [[nodiscard]] static bool isAvailable();

    [[nodiscard]] static QString fontFamily();

    static void applyApplicationFont();

    [[nodiscard]] static QFont font(const QString &role, const QFont &fallback = QFont());
};

} // namespace OCC
