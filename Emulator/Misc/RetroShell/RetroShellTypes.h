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
// Enumerations
//

/// RetroShell special key
enum class RSKey : long
{
    UP,
    DOWN,
    LEFT,
    RIGHT,
    DEL,
    CUT,
    BACKSPACE,
    HOME,
    END,
    TAB,
    RETURN,
    CR
};

struct RSKeyEnum : utl::Reflectable<RSKeyEnum, RSKey>
{
    static constexpr long minVal = 0;
    static constexpr long maxVal = long(RSKey::CR);

    static const char *prefix() { return "RSKEY"; }
    static const char *_key(RSKey value)
    {
        switch (value) {

            case RSKey::UP:              return "UP";
            case RSKey::DOWN:            return "DOWN";
            case RSKey::LEFT:            return "LEFT";
            case RSKey::RIGHT:           return "RIGHT";
            case RSKey::DEL:             return "DEL";
            case RSKey::CUT:             return "CUT";
            case RSKey::BACKSPACE:       return "BACKSPACE";
            case RSKey::HOME:            return "HOME";
            case RSKey::END:             return "END";
            case RSKey::TAB:             return "TAB";
            case RSKey::RETURN:          return "RETURN";
            case RSKey::CR:              return "CR";
        }
        return "???";
    }
};

}
