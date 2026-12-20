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

enum class CartType : long
{
    NONE,

    A26_0840,
    A26_0FA0,
    A26_2IN1,
    A26_4IN1,
    A26_8IN1,
    A26_16IN1,
    A26_32IN1,
    A26_64IN1,
    A26_128IN1,
    A26_2K,
    A26_3E,
    A26_3EX,
    A26_3EP,
    A26_3F,
    A26_4A50,
    A26_4K,        // Standard Atari Cartridge
    A26_4KSC,
    A26_AR,
    A26_BF,
    A26_BFSC,
    A26_BUS,
    A26_CDF,
    A26_CM,
    A26_CTY,
    A26_CV,
    A26_DF,
    A26_DFSC,
    A26_DPC,
    A26_DPCP,
    A26_E0,
    A26_E7,
    A26_EF,
    A26_EFSC,
    A26_F0,
    A26_F4,
    A26_F4SC,
    A26_F6,
    A26_F6SC,
    A26_F8,
    A26_F8SC,
    A26_FA,
    A26_FA2,
    A26_FC,
    A26_FE,
    A26_MDM,
    A26_MVC,
    A26_SB,
    A26_TVBOY,
    A26_UA,
    A26_UASW,
    A26_WD,
    A26_WDSW,
    A26_X07,

    UNKNOWN
};

struct CartTypeEnum : utl::Reflectable<CartTypeEnum, CartType> {

    static constexpr long minVal = 0;
    static constexpr long maxVal = long(CartType::UNKNOWN);

    static const char *prefix() { return "CART"; }
    static const char *_key(CartType value)
    {
        switch (value) {

            case CartType::NONE:     return "NONE";

            case CartType::A26_0840:     return "0840";
            case CartType::A26_0FA0:     return "0FA0";
            case CartType::A26_2IN1:     return "2IN1";
            case CartType::A26_4IN1:     return "4IN1";
            case CartType::A26_8IN1:     return "8IN1";
            case CartType::A26_16IN1:    return "16IN1";
            case CartType::A26_32IN1:    return "32IN1";
            case CartType::A26_64IN1:    return "64IN1";
            case CartType::A26_128IN1:   return "128IN1";
            case CartType::A26_2K:       return "2K";
            case CartType::A26_3E:       return "3E";
            case CartType::A26_3EX:      return "3EX";
            case CartType::A26_3EP:      return "3EP";
            case CartType::A26_3F:       return "3F";
            case CartType::A26_4K:       return "4K";
            case CartType::A26_4A50:     return "4A50";
            case CartType::A26_4KSC:     return "4KSC";
            case CartType::A26_AR:       return "AR";
            case CartType::A26_BF:       return "BF";
            case CartType::A26_BFSC:     return "BFSC";
            case CartType::A26_BUS:      return "BUS";
            case CartType::A26_CDF:      return "CDF";
            case CartType::A26_CM:       return "CM";
            case CartType::A26_CTY:      return "CTY";
            case CartType::A26_CV:       return "CV";
            case CartType::A26_DF:       return "DF";
            case CartType::A26_DFSC:     return "DFSC";
            case CartType::A26_DPC:      return "DPC";
            case CartType::A26_DPCP:     return "DPCP";
            case CartType::A26_E0:       return "E0";
            case CartType::A26_E7:       return "E7";
            case CartType::A26_EF:       return "EF";
            case CartType::A26_EFSC:     return "EFSC";
            case CartType::A26_F0:       return "F0";
            case CartType::A26_F4:       return "F4";
            case CartType::A26_F4SC:     return "F4SC";
            case CartType::A26_F6:       return "F6";
            case CartType::A26_F6SC:     return "F6SC";
            case CartType::A26_F8:       return "F8";
            case CartType::A26_F8SC:     return "F8SC";
            case CartType::A26_FA:       return "FA";
            case CartType::A26_FA2:      return "FA2";
            case CartType::A26_FC:       return "FC";
            case CartType::A26_FE:       return "FE";
            case CartType::A26_MDM:      return "MDM";
            case CartType::A26_MVC:      return "MVC";
            case CartType::A26_SB:       return "SB";
            case CartType::A26_TVBOY:    return "TVBOY";
            case CartType::A26_UA:       return "UA";
            case CartType::A26_UASW:     return "UASW";
            case CartType::A26_WD:       return "WD";
            case CartType::A26_WDSW:     return "WDSW";
            case CartType::A26_X07:      return "X07";

            case CartType::UNKNOWN:  return "UNKNOWN";
        }
        return "???";
    }

    static const char *help(CartType value) { return ""; }
};


//
// Structures
//

typedef struct {

    CartType cartType;
    char sha1[41];              // 40 lowercase hex digits
    const char *name;           // Title from the cartridge database ("" if not listed)
    const char *manufacturer;   // From the cartridge database ("" if unknown)
    u16 year;                   // From the cartridge database (0 if unknown)
    bool supported;             // Indicates whether the emulator supports the type
}
CartTraits;

/*
typedef struct
{
    CartridgeType type;
}
CartridgeTraits;
*/

typedef struct
{

}
CartridgeInfo;

}
