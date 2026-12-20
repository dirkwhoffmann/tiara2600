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
/// @file

#pragma once

#include "BasicTypes.h"

namespace tiara {

//
// Constants
//

static constexpr auto PORT_1 = 0;
static constexpr auto PORT_2 = 1;


//
// Constants
//

// Charge of a fully charged paddle capacitor (see TIA::updatePots)
static constexpr i32 POT_CHARGED = 1 << 24;


//
// Enumerations
//

/// Control port device
enum class ControlPortDevice : long
{
    NONE,      ///< No device
    MOUSE,     ///< Mouse
    JOYSTICK,  ///< Joystick
    PADDLE     ///< Pair of paddles
};

struct ControlPortDeviceEnum : utl::Reflectable<ControlPortDeviceEnum, ControlPortDevice> {

    static constexpr long minVal = 0;
    static constexpr long maxVal = long(ControlPortDevice::PADDLE);

    static const char *prefix() { return "CPDEVICE"; }
    static const char *_key(ControlPortDevice value)
    {
        switch (value) {

            case ControlPortDevice::NONE:      return "NONE";
            case ControlPortDevice::MOUSE:     return "MOUSE";
            case ControlPortDevice::JOYSTICK:  return "JOYSTICK";
            case ControlPortDevice::PADDLE:    return "PADDLE";
        }
        return "???";
    }
};

}
