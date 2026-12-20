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

/// Logic analyzer probes
enum class Probe : long
{
    NONE,                         ///< Unconnected

    // Logic board
    ADDR_BUS,                     ///< Address bus
    DATA_BUS,                     ///< Data bus
    STROBE,                       ///< Strobe signals

    // TIA
    PHI1,                         ///< PHI1 (Horizontal counter)
    PHI2,                         ///< PHI2 (Horizontal counter)
    RDY,                          ///< Ready signal
    SEC,                          ///< SEC
    SECL,                         ///< SEC latch
    HMC,                          ///< HMC
    VSYNC,                        ///< Vertical Sync
    VBLANK,                       ///< Vertical Blank
    HBLANK,                       ///< Horizontal Blank

    // PIA
    INTIM,                        ///< Interval timer
};

struct ProbeEnum : utl::Reflectable<ProbeEnum, Probe> {

    static constexpr long minVal = 0;
    static constexpr long maxVal = long(Probe::INTIM);

    static const char *prefix() { return "PROBE"; }
    static const char *_key(Probe value)
    {
        switch (value) {

            case Probe::NONE:        return "NONE";
            case Probe::ADDR_BUS:    return "ADDR_BUS";
            case Probe::DATA_BUS:    return "DATA_BUS";
            case Probe::STROBE:      return "STROBE";
            case Probe::PHI1:        return "PHI1";
            case Probe::PHI2:        return "PHI2";
            case Probe::RDY:         return "RDY";
            case Probe::SEC:         return "SEC";
            case Probe::SECL:        return "SECL";
            case Probe::HMC:         return "HMC";
            case Probe::VSYNC:       return "VSYNC";
            case Probe::VBLANK:      return "VBLANK";
            case Probe::HBLANK:      return "HBLANK";
            case Probe::INTIM:       return "INTIM";
        }
        return "???";
    }

    static const char *help(Probe value) { return ""; }
};

//
// Structures
//

typedef struct
{
    u16 addrBus;
    u8 dataBus;
    u8 strobe;
    bool phi1;
    bool phi2;
    bool rdy;
    bool sec;
    bool secl;
    u8 hmc;
    bool vsync;
    bool vblank;
    bool hblank;
    u8 intim;
}
LaSignals;

}
