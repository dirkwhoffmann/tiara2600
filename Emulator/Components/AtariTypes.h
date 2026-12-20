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
// Type aliases
//

typedef i64 Cycle;


//
// Enumerations
//

enum class Slider : long
{
    RESET,
    SELECT,
    COLOR,
    DIFFA,
    DIFFB
};

struct SliderEnum : utl::Reflectable<SliderEnum, Slider>
{
    static constexpr long minVal = 0;
    static constexpr long maxVal = long(Slider::DIFFB);

    static const char *prefix() { return "SLIDER"; }
    static const char *_key(Slider value)
    {
        switch (value) {

            case Slider::RESET:  return "RESET";
            case Slider::SELECT: return "SELECT";
            case Slider::COLOR:  return "COLOR";
            case Slider::DIFFA:  return "DIFFA";
            case Slider::DIFFB:  return "DIFFB";
        }
        return "???";
    }
};

enum class Warp : long
{
    AUTO,  // TODO: REMOVE
    NEVER,
    ALWAYS
};

struct WarpModeEnum : utl::Reflectable<WarpModeEnum, Warp>
{
    static constexpr long minVal = 0;
    static constexpr long maxVal = long(Warp::ALWAYS);

    static const char *prefix() { return "WARP"; }
    static const char *_key(Warp value)
    {
        switch (value) {

            case Warp::AUTO:     return "WARP_AUTO";
            case Warp::NEVER:    return "WARP_NEVER";
            case Warp::ALWAYS:   return "WARP_ALWAYS";
        }
        return "???";
    }

    static const char *help(Warp value) { return ""; }
};

/* Swift imports the members without the SLOT_ prefix (e.g., EventSlot.PIA),
 * because the prefix matches the type name.
 */
enum __attribute__((enum_extensibility(open))) SLOT : long
{
    // Primary slots
    SLOT_PIA,                       // Interval timer
    SLOT_SEC,                       // Enables secondary slots

    // Secondary slots
    SLOT_TER,                       // Enables tertiary slots

    // Tertiary slots
    SLOT_RSH,                       // Retro Shell
    SLOT_SWI,                       // Console switches
    SLOT_SRV,                       // Remote server manager
    SLOT_BTR,                       // Beam traps
    SLOT_INS,                       // Handles periodic calls to inspect()

    SLOT_COUNT
};
typedef SLOT EventSlot;

struct EventSlotEnum : utl::Reflectable<EventSlotEnum, EventSlot>
{
    static constexpr long minVal = 0;
    static constexpr long maxVal = SLOT_COUNT - 1;

    static const char *prefix() { return "SLOT"; }
    static const char *_key(long value)
    {
        switch (value) {

            case SLOT_PIA:      return "PIA";
            case SLOT_SEC:      return "SEC";

            case SLOT_TER:      return "TER";

            case SLOT_RSH:      return "RSH";
            case SLOT_SWI:      return "SWI";
            case SLOT_SRV:      return "SRV";
            case SLOT_BTR:      return "BTR";
            case SLOT_INS:      return "INS";

            case SLOT_COUNT:    return "???";
        }
        return "???";
    }
};

enum __attribute__((enum_extensibility(open))) EventID : i8
{
    EVENT_NONE          = 0,

    //
    // Events in the primary event table
    //

    // PIA slot
    PIA_TICK            = 1,
    PIA_EXPIRE,
    PIA_EVENT_COUNT,

    // SEC slot
    SEC_TRIGGER         = 1,
    SEC_EVENT_COUNT,

    //
    // Events in secondary event table
    //

    // SEC slot
    TER_TRIGGER         = 1,
    TER_EVENT_COUNT,

    //
    // Events in tertiary event table
    //

    // Retro shell
    RSH_WAKEUP          = 1,
    RSH_EVENT_COUNT,

    // Console switches
    SWI_ON              = 1,
    SWI_OFF,
    SWI_EVENT_COUNT,

    // Remote server manager
    SRV_LAUNCH_DAEMON   = 1,
    SRV_EVENT_COUNT,

    // Beamtrap event slot
    BTR_TRIGGER         = 1,
    BTR_EVENT_COUNT,
    
    // Inspector slot
    INS_ATARI           = 1,
    INS_CPU,
    INS_MEM,
    INS_TIA,
    INS_PIA,
    INS_EVENTS,
    INS_EVENT_COUNT
};

typedef u32 RunLoopFlags;

namespace RL {

const u32 STOP              = (1 << 0);
const u32 WARP_ON           = (1 << 1);
const u32 WARP_OFF          = (1 << 2);
const u32 BREAKPOINT        = (1 << 3);
const u32 WATCHPOINT        = (1 << 4);
const u32 BEAMTRAP          = (1 << 5);
const u32 CPU_JAM           = (1 << 6);
const u32 STEP_CYCLE        = (1 << 7);
const u32 STEP_INSTRUCTION  = (1 << 8);
const u32 STEP_LINE         = (1 << 9);
const u32 STEP_FRAME        = (1 << 10);
const u32 SYNC_THREAD       = (1 << 11);
}


//
// Structures
//

typedef struct
{
    //! Warp mode
    Warp warpMode;

    //! Emulator speed in percent (100 is native speed)
    isize speedBoost;

    //! Vertical Synchronization
    bool vsync;

    //! Number of run-ahead frames (0 = run-ahead is disabled)
    isize runAhead;

    //! Enable emulation optimizations and experimental speed-ups
    isize fastPaths;
}
AtariConfig;

typedef struct
{
    u32 crc32;
    u64 fnv64;

    const char *title;
    const char *subtitle;
    const char *revision;

    bool isCommodoreRom;
    bool isPatchedRom;
    bool isMega65Rom;
}
RomInfo;

typedef struct
{
    EventSlot slot;
    EventID eventId;
    const char *eventName;

    // Trigger cycle of the event
    Cycle trigger;
    Cycle triggerRel;

    // Trigger frame relative to the current frame
    long frameRel;

    // The trigger cycle translated to a beam position.
    long vpos;
    long hpos;
}
EventSlotInfo;

typedef struct
{
    Cycle cpuProgress;
    i64 frame;
    RunLoopFlags flags;
    bool slider[5];

    // Events
    EventSlotInfo slotInfo[SLOT_COUNT];
}
AtariInfo;

}
