// SPDX-FileCopyrightText: 2026 T-Systems International
// SPDX-License-Identifier: GPL-2.0-or-later

#pragma once

#include "owncloudlib.h"

#include <QPalette>

namespace OCC
{

class OWNCLOUDSYNC_EXPORT NmcDesignPalette final
{
public:
    NmcDesignPalette() = delete;

    [[nodiscard]] static QPalette create(const QPalette &basePalette, bool darkMode);
};

} // namespace OCC
