// -----------------------------------------------------------------------------
// This file is part of Tiara2600
//
// Copyright (C) Dirk W. Hoffmann. www.dirkwhoffmann.de
// This FILE is dual-licensed. You are free to choose between:
//
//     - The GNU General Public License v3 (or any later version)
//     - The Mozilla Public License v2
//
// SPDX-License-Identifier: GPL-3.0-or-later OR MPL-2.0
// -----------------------------------------------------------------------------

#pragma once

#include "CoreConfig.h"
#include "CoreObject.h"

namespace tiara {

/* Suspends the emulator thread for the lifetime of this object. A call from
 * the emulator thread itself is ignored, because the emulator thread cannot
 * wait for itself.
 */
class Suspension : CoreObject {

    const class Emulator &emulator;
    bool active;

public:

    Suspension(const class Emulator &emulator);
    ~Suspension();

    const char *objectName() const override { return "Suspension"; }
};

#define SUSPENDED Suspension _suspension(emulator);

}
