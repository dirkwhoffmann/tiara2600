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
#include "ThreadTypes.h"
#include "AtariTypes.h"

namespace tiara {

//
// Enumerations
//

enum class DebugFlag : long
{
    // General
    XFILES,            ///< Report paranormal activity
    CNF_DEBUG,         ///< Debug configuration code
    DEF_DEBUG,         ///< Debug the user defaults storage

    // Emulator
    RUN_DEBUG,         ///< Debug the run loop and component states
    TIM_DEBUG,         ///< Debug thread synchronization
    WARP_DEBUG,        ///< Debug warp mode
    CMD_DEBUG,         ///< Debug the command queue
    MSG_DEBUG,         ///< Debug the message queue
    SNP_DEBUG,         ///< Debug snapshots

    // Run ahead
    RUA_DEBUG,         ///< Inform about run-ahead activity
    RUA_CHECKSUM,      ///< Verify the integrity of the run-ahead instance
    RUA_ON_STEROIDS,   ///< Update the run-ahead instance in every frame

    // CPU
    CPU_DEBUG,         ///< Debug the CPU
    IRQ_DEBUG,         ///< Debug interrupts

    // Memory
    MEM_DEBUG,         ///< Debug memory accesses

    // TIA
    TIA_DEBUG,         ///< Debug the Television Interface Adapter
    TIA_REG_DEBUG,     ///< Debug TIA register accesses
    AUD_DEBUG,         ///< Debug the Sound Interface Device
    AUDREG_DEBUG,      ///< Debug TIA audio register accesses
    AUDBUF_DEBUG,      ///< Debug the audio buffers
    AUDVOL_DEBUG,      ///< Debug the audio volumes

    // PIA
    PIA_DEBUG,         ///< Debug the RAM Input/Output Timer
    PIA_REG_DEBUG,     ///< Debug the PIA register accesses

    // Media
    CRT_DEBUG,         ///< Debug cartridges
    FILE_DEBUG,        ///< Debug the handling of media files

    // Peripherals
    JOY_DEBUG,         ///< Debug the joysticks
    DRV_DEBUG,         ///< Debug the floppy drives
    PRT_DEBUG,         ///< Debug the control port and connected devices
    EXP_DEBUG,         ///< Debug the expansion port
    USR_DEBUG,         ///< User port

    // Other components
    REU_DEBUG,         ///< Debug the REU memory expansion
    SCK_DEBUG,         ///< Debug the socket interface
    SRV_DEBUG,         ///< Debug the remote servers

    //! Forced error condition
    FORCE_SNAP_TOO_OLD,
    FORCE_SNAP_TOO_NEW,
    FORCE_SNAP_IS_BETA,
    FORCE_SNAP_CORRUPTED,
    FORCE_CRT_UNKNOWN,
    FORCE_CRT_UNSUPPORTED,
};

struct DebugFlagEnum : utl::Reflectable<DebugFlagEnum, DebugFlag>
{
    static constexpr long minVal = 0;
    static constexpr long maxVal = long(DebugFlag::FORCE_CRT_UNSUPPORTED);

    static const char *prefix() { return "FLAG"; }
    static const char *_key(DebugFlag value)
    {
        switch (value) {

            case DebugFlag::XFILES:                   return "XFILES";
            case DebugFlag::CNF_DEBUG:                return "CNF_DEBUG";
            case DebugFlag::DEF_DEBUG:                return "DEF_DEBUG";

                // Emulator
            case DebugFlag::RUN_DEBUG:                return "RUN_DEBUG";
            case DebugFlag::TIM_DEBUG:                return "TIM_DEBUG";
            case DebugFlag::WARP_DEBUG:               return "WARP_DEBUG";
            case DebugFlag::CMD_DEBUG:                return "CMD_DEBUG";
            case DebugFlag::MSG_DEBUG:                return "MSG_DEBUG";
            case DebugFlag::SNP_DEBUG:                return "SNP_DEBUG";

                // Run-ahead
            case DebugFlag::RUA_DEBUG:                return "RUA_DEBUG";
            case DebugFlag::RUA_CHECKSUM:             return "RUA_CHECKSUM";
            case DebugFlag::RUA_ON_STEROIDS:          return "RUA_ON_STEROIDS";

                // CPU
            case DebugFlag::CPU_DEBUG:                return "CPU_DEBUG";
            case DebugFlag::IRQ_DEBUG:                return "IRQ_DEBUG";

                // Memory
            case DebugFlag::MEM_DEBUG:                return "MEM_DEBUG";

                // TIA
            case DebugFlag::TIA_DEBUG:                return "TIA_DEBUG";
            case DebugFlag::TIA_REG_DEBUG:            return "TIA_REG_DEBUG";
            case DebugFlag::AUD_DEBUG:                return "AUD_DEBUG";
            case DebugFlag::AUDREG_DEBUG:             return "AUDREG_DEBUG";
            case DebugFlag::AUDBUF_DEBUG:             return "AUDBUF_DEBUG";
            case DebugFlag::AUDVOL_DEBUG:             return "AUDVOL_DEBUG";

                // PIA
            case DebugFlag::PIA_DEBUG:               return "PIA_DEBUG";
            case DebugFlag::PIA_REG_DEBUG:           return "PIA_REG_DEBUG";

                // Media
            case DebugFlag::CRT_DEBUG:                return "CRT_DEBUG";
            case DebugFlag::FILE_DEBUG:               return "FILE_DEBUG";

                // Peripherals
            case DebugFlag::JOY_DEBUG:                return "JOY_DEBUG";
            case DebugFlag::DRV_DEBUG:                return "DRV_DEBUG";
            case DebugFlag::PRT_DEBUG:                return "PRT_DEBUG";
            case DebugFlag::EXP_DEBUG:                return "EXP_DEBUG";
            case DebugFlag::USR_DEBUG:                return "USR_DEBUG";

                // Other components
            case DebugFlag::REU_DEBUG:                return "REU_DEBUG";
            case DebugFlag::SCK_DEBUG:                return "SCK_DEBUG";
            case DebugFlag::SRV_DEBUG:                return "SRV_DEBUG";

                // Forced error conditions
            case DebugFlag::FORCE_SNAP_TOO_OLD:       return "FORCE_SNAP_TOO_OLD";
            case DebugFlag::FORCE_SNAP_TOO_NEW:       return "FORCE_SNAP_TOO_NEW";
            case DebugFlag::FORCE_SNAP_IS_BETA:       return "FORCE_SNAP_IS_BETA";
            case DebugFlag::FORCE_SNAP_CORRUPTED:     return "FORCE_SNAP_CORRUPTE";
            case DebugFlag::FORCE_CRT_UNKNOWN:        return "FORCE_CRT_UNKNOWN";
            case DebugFlag::FORCE_CRT_UNSUPPORTED:    return "FORCE_CRT_UNSUPPORTED";
        }
        return "???";
    }

    static const char *help(DebugFlag value)
    {
        switch (value) {

                //General
            case DebugFlag::XFILES:                   return "Report paranormal activity";
            case DebugFlag::CNF_DEBUG:                return "Configuration";
            case DebugFlag::DEF_DEBUG:                return "User defaults";

                // Emulator
            case DebugFlag::RUN_DEBUG:                return "Run loop, component states";
            case DebugFlag::TIM_DEBUG:                return "Thread synchronization";
            case DebugFlag::WARP_DEBUG:               return "Warp mode";
            case DebugFlag::CMD_DEBUG:                return "RSCommand queue";
            case DebugFlag::MSG_DEBUG:                return "Message queue";
            case DebugFlag::SNP_DEBUG:                return "Serializing (snapshots)";

                // Run ahead
            case DebugFlag::RUA_DEBUG:                return "Inform about run-ahead activity";
            case DebugFlag::RUA_CHECKSUM:             return "Verify the integrity of the run-ahead instance";
            case DebugFlag::RUA_ON_STEROIDS:          return "Update the run-ahead instance in every frame";

                // CPU
            case DebugFlag::CPU_DEBUG:                return "CPU";
            case DebugFlag::IRQ_DEBUG:                return "Interrupts";

                // Memory
            case DebugFlag::MEM_DEBUG:                return "RAM and ROM";

                // PIA
            case DebugFlag::PIA_DEBUG:                return "Peripheral Interface Adapter";
            case DebugFlag::PIA_REG_DEBUG:            return "PIA registers";

                // TIA
            case DebugFlag::TIA_DEBUG:                return "Television Interface Adapter";
            case DebugFlag::TIA_REG_DEBUG:            return "TIA registers";
            case DebugFlag::AUD_DEBUG:                return "TIA sound";
            case DebugFlag::AUDREG_DEBUG:             return "TIA sound (Registers)";
            case DebugFlag::AUDVOL_DEBUG:             return "TIA sound (Volumes)";
            case DebugFlag::AUDBUF_DEBUG:             return "Audio buffers";

                // Media
            case DebugFlag::CRT_DEBUG:                return "Cartridges";
            case DebugFlag::FILE_DEBUG:               return "Media files (D64,T64,...)";

                // Peripherals
            case DebugFlag::JOY_DEBUG:                return "Joystick";
            case DebugFlag::DRV_DEBUG:                return "Floppy drives";
            case DebugFlag::PRT_DEBUG:                return "Control ports and connected devices";
            case DebugFlag::EXP_DEBUG:                return "Expansion port";
            case DebugFlag::USR_DEBUG:                return "User port";

                // Other components
            case DebugFlag::REU_DEBUG:                return "REU memory expansion";
            case DebugFlag::SCK_DEBUG:                return "Sockets";
            case DebugFlag::SRV_DEBUG:                return "Remote servers";

                // Forced error conditions
            case DebugFlag::FORCE_SNAP_TOO_OLD:       return "";
            case DebugFlag::FORCE_SNAP_TOO_NEW:       return "";
            case DebugFlag::FORCE_SNAP_IS_BETA:       return "";
            case DebugFlag::FORCE_SNAP_CORRUPTED:     return "";
            case DebugFlag::FORCE_CRT_UNKNOWN:        return "";
            case DebugFlag::FORCE_CRT_UNSUPPORTED:    return "";
        }
        return "???";
    }
};


//
// Structures
//

//! The current emulator state
typedef struct
{
    ExecState state;        ///< The current emulator state
    bool powered;           ///< Indicates if the emulator is powered on
    bool paused;            ///< Indicates if emulation is paused
    bool running;           ///< Indicates if the emulator is running
    bool suspended;         ///< Indicates if the emulator is in suspended state
    bool warping;           ///< Indicates if warp mode is currently on
    bool tracking;          ///< Indicates if track mode is enabled
}
EmulatorInfo;

//! Collected run-time data
typedef struct
{
    double cpuLoad;         ///< Measured CPU load
    double fps;             ///< Measured frames per seconds
    isize resyncs;          ///< Number of out-of-sync conditions
}
EmulatorMetrics;

}
