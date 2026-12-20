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
#include "AtariTypes.h"

namespace tiara {


/// PIA registers
enum class PIARegister : long
{
    SWCHA,      ///< 00   11111111  Port A; input or output (read or write)
    SWACNT,     ///< 01   11111111  Port A DDR, 0=input, 1=output
    SWCHB,      ///< 02   11111111  Port B; console switches (read only)
    SWBCNT,     ///< 03   11111111  Port B DDR (hardwired as input)
    INTIM,      ///< 04   11111111  Timer output (read only)
    INSTAT,     ///< 05   11......  Timer Status (read only, undocumented)

    UNUSED_06,         ///< 06   unused
    UNUSED_07,         ///< 07   unused
    UNUSED_08,         ///< 08   unused
    UNUSED_09,         ///< 09   unused
    UNUSED_0A,         ///< 0A   unused
    UNUSED_0B,         ///< 0B   unused
    UNUSED_0C,         ///< 0C   unused
    UNUSED_0D,         ///< 0D   unused
    UNUSED_0E,         ///< 0E   unused
    UNUSED_0F,         ///< 0F   unused
    UNUSED_10,         ///< 10   unused
    UNUSED_11,         ///< 11   unused
    UNUSED_12,         ///< 12   unused
    UNUSED_13,         ///< 13   unused

    TIM1T,      ///< 14   11111111  set 1 clock interval (838 nsec/interval)
    TIM8T,      ///< 15   11111111  set 8 clock interval (6.7 usec/interval)
    TIM64T,     ///< 16   11111111  set 64 clock interval (53.6 usec/interval)
    T1024T,     ///< 17   11111111  set 1024 clock interval (858.2 usec/interval)

    UNUSED_18,         ///< 18   unused
    UNUSED_19,         ///< 19   unused
    UNUSED_1A,         ///< 1A   unused
    UNUSED_1B,         ///< 1B   unused
    UNUSED_1C,         ///< 1C   unused
    UNUSED_1D,         ///< 1D   unused
    UNUSED_1E,         ///< 1E   unused
    UNUSED_1F,         ///< 1F   unused

    // Placeholder
    VOID
};

struct PIARegisterEnum : utl::Reflectable<PIARegisterEnum, PIARegister> {

    static constexpr long minVal = 0;
    static constexpr long maxVal = long(PIARegister::VOID);

    static const char *prefix() { return "PIA"; }
    static const char *_key(PIARegister value)
    {
        switch (value) {

            case PIARegister::SWCHA:     return "SWCHA";
            case PIARegister::SWACNT:    return "SWACNT";
            case PIARegister::SWCHB:     return "SWCHB";
            case PIARegister::SWBCNT:    return "SWBCNT";
            case PIARegister::INTIM:     return "INTIM";
            case PIARegister::INSTAT:    return "INSTAT";

            case PIARegister::UNUSED_06:        return "06";
            case PIARegister::UNUSED_07:        return "07";
            case PIARegister::UNUSED_08:        return "08";
            case PIARegister::UNUSED_09:        return "09";
            case PIARegister::UNUSED_0A:        return "0A";
            case PIARegister::UNUSED_0B:        return "0B";
            case PIARegister::UNUSED_0C:        return "0C";
            case PIARegister::UNUSED_0D:        return "0D";
            case PIARegister::UNUSED_0E:        return "0E";
            case PIARegister::UNUSED_0F:        return "0F";
            case PIARegister::UNUSED_10:        return "10";
            case PIARegister::UNUSED_11:        return "11";
            case PIARegister::UNUSED_12:        return "12";
            case PIARegister::UNUSED_13:        return "13";

            case PIARegister::TIM1T:     return "TIM1T";
            case PIARegister::TIM8T:     return "TIM8T";
            case PIARegister::TIM64T:    return "TIM64T";
            case PIARegister::T1024T:    return "T1024T";

            case PIARegister::UNUSED_18:        return "18";
            case PIARegister::UNUSED_19:        return "19";
            case PIARegister::UNUSED_1A:        return "1A";
            case PIARegister::UNUSED_1B:        return "1B";
            case PIARegister::UNUSED_1C:        return "1C";
            case PIARegister::UNUSED_1D:        return "1D";
            case PIARegister::UNUSED_1E:        return "1E";
            case PIARegister::UNUSED_1F:        return "1F";

            case PIARegister::VOID:      return "VOID";
        }
        return "???";
    }
};

/// Ram startup pattern
enum class RamPattern : long
{
    ZEROES,     ///< Initialize with all zeroes
    ONES,       ///< Initialize with all ones
    RANDOM,     ///< Initialize with pseudo-random values
    ATARI_7800, ///< Initialize with the Atari 7800 pattern from Stella
};

struct RamPatternEnum : utl::Reflectable<RamPatternEnum, RamPattern> {

    static constexpr long minVal = 0;
    static constexpr long maxVal = long(RamPattern::ATARI_7800);

    static const char *prefix() { return "RAM_PATTERN"; }
    static const char *_key(RamPattern value)
    {
        switch (value) {

            case RamPattern::ZEROES:        return "ZEROES";
            case RamPattern::ONES:          return "ONES";
            case RamPattern::RANDOM:        return "RANDOM";
            case RamPattern::ATARI_7800:    return "ATARI_7800";
        }
        return "???";
    }

    static const char *help(RamPattern value) { return ""; }
};

//
// Structures
//

typedef struct
{
    RamPattern ramPattern;
}
PIAConfig;

typedef struct
{
    u8 reg;
    u8 dir;
    u8 ext;
    u8 port;
}
PIAPortInfo;

typedef struct
{
    u8 intim;
    isize counter;
    isize interval;
}
PIATimerInfo;

typedef struct
{
    u8 intena;
    u8 instat;
    bool posEdgeDetect;
}
PIAIrqInfo;

typedef struct
{
    PIAPortInfo portA;
    PIAPortInfo portB;
    PIATimerInfo timer;
    PIAIrqInfo irq;
}
PIAInfo;

typedef struct
{

}
PIAMetrics;

}
