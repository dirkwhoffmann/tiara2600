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
#include <exception>

namespace tiara {

//
// Enumerations
//

/// Emulator message
enum class Msg : long
{
    NONE,               ///< Unclassified

    // Execution state
    CONFIG,             ///< The configuration has changed
    POWER,              ///< The emulator has been powered on or off
    RUN,                ///< The emulator has entered STATE_RUNNING
    PAUSE,              ///< The emulator has entered STATE_PAUSED
    STEP,               ///< The emulator has stepped a single instruction
    RESET,              ///< The emulator has been reset
    SHUTDOWN,           ///< The emulator has been shut down
    ABORT,              ///< The emulator requests the GUI to quit the app
    WARP,               ///< The emulator has entered or exited warp mode
    TRACK,              ///< The emulator has entered or exited track mode
    MUTE,               ///< The emulator has been muted or unmuted

    // Retro shell
    RSH_CLOSE,          ///< RetroShell has been closed
    RSH_UPDATE,         ///< RetroShell has generated new output
    RSH_DEBUGGER,       ///< The RetroShell debugger has been opend or closed
    RSH_WAIT,           ///< Execution has peen postponed due to a wait command
    RSH_ERROR,          ///< RSCommand execution has been aborted due to an error

    // CPU
    GUARD_UPDATED,      ///< The guard list has beed modified
    BREAKPOINT_REACHED, ///< A breakpoint has been reached
    WATCHPOINT_REACHED, ///< A watchpoint has been reached
    CPU_JUMPED,         ///< The program counter has been modified manually
    CPU_JAMMED,         ///< The CPU has halted due to an illegal instruction

    // TIA
    // MSG_BEAMTRAP_UPDATED,   ///< The beamtrap list has beed modified
    BEAMTRAP_REACHED,   ///< A beam position from the beamtrap list has been reached
    TIA_REVISION,       ///< TIA revision change

    // Serial Port (IEC Bus)
    SER_BUSY,           ///< The IEC bus is transferring data
    SER_IDLE,           ///< The IEC bus has returned to idle state

    // Floppy drives
    DRIVE_CONNECT,      ///< A floppy drive has been connected or disconnected
    DRIVE_POWER,        ///< The emulator has been powered on
    DRIVE_POWER_SAVE,   ///< Fast paths have been enabled or disabled
    DRIVE_READ,         ///< The floopy drive has switched to read mode
    DRIVE_WRITE,        ///< The floppy drive has switched to write mode
    DRIVE_LED,          ///< The green drive LED has switched on or off
    DRIVE_MOTOR,        ///< The disk has started or stopped spinning
    DRIVE_STEP,         ///< The drive head has stepped
    DISK_INSERT,        ///< A disk has been inserted
    DISK_EJECT,         ///< A disk has been ejected
    DISK_PROTECTED,     ///< The write protection status has changed
    DISK_MODIFIED,      ///< The disk needs saving
    FILE_FLASHED,       ///< A file has been flashed into memory

    // Monitor
    MON_SETTING,        ///< The monitor configuration has changed

    // Peripherals (Expansion port)
    CRT_ATTACHED,       ///< A cartridge has been plugged into the expansion port

    // Peripherals (Mouse)
    SHAKING,            ///< A shaking mouse has been detected

    // Snapshots
    SNAPSHOT_RESTORED,  ///< A snapshot has been restored

    // Debugging
    DMA_DEBUG,          ///< The logic Analyzer has been started or stopped

    // Remote server
    SRV_STATE,
    SRV_RECEIVE,
    SRV_SEND
};


struct MsgEnum : utl::Reflectable<MsgEnum, Msg> {

    static constexpr long minVal = 0;
    static constexpr long maxVal = long(Msg::SRV_SEND);

    static const char *prefix() { return "MSG"; }
    static const char *_key(Msg value)
    {
        switch (value) {

            case Msg::NONE:                  return "NONE";

            case Msg::CONFIG:                return "CONFIG";
            case Msg::STEP:                  return "STEP";
            case Msg::POWER:                 return "POWER";
            case Msg::RUN:                   return "RUN";
            case Msg::PAUSE:                 return "PAUSE";
            case Msg::RESET:                 return "RESET";
            case Msg::SHUTDOWN:              return "SHUTDOWN";
            case Msg::ABORT:                 return "ABORT";
            case Msg::WARP:                  return "WARP";
            case Msg::TRACK:                 return "TRACK";
            case Msg::MUTE:                  return "MUTE";

            case Msg::RSH_CLOSE:             return "RSH_CLOSE";
            case Msg::RSH_UPDATE:            return "RSH_UPDATE";
            case Msg::RSH_DEBUGGER:          return "RSH_DEBUGGER";
            case Msg::RSH_WAIT:              return "RSH_WAIT";
            case Msg::RSH_ERROR:             return "RSH_ERROR";
                
            case Msg::GUARD_UPDATED:         return "GUARD_UPDATED";
            case Msg::BREAKPOINT_REACHED:    return "BREAKPOINT_REACHED";
            case Msg::WATCHPOINT_REACHED:    return "WATCHPOINT_REACHED";
            case Msg::BEAMTRAP_REACHED:      return "BEAMTRAP_REACHED";
            case Msg::CPU_JUMPED:            return "CPU_JUMPED";
            case Msg::CPU_JAMMED:            return "CPU_JAMMED";

            case Msg::TIA_REVISION:          return "TIA_REVISION";

            case Msg::SER_BUSY:              return "SER_BUSY";
            case Msg::SER_IDLE:              return "SER_IDLE";

            case Msg::DRIVE_CONNECT:         return "DRIVE_CONNECT";
            case Msg::DRIVE_POWER:           return "DRIVE_POWER";
            case Msg::DRIVE_POWER_SAVE:      return "DRIVE_POWER_SAVE";
            case Msg::DRIVE_READ:            return "DRIVE_READ";
            case Msg::DRIVE_WRITE:           return "DRIVE_WRITE";
            case Msg::DRIVE_LED:             return "DRIVE_LED";
            case Msg::DRIVE_MOTOR:           return "DRIVE_MOTOR";
            case Msg::DRIVE_STEP:            return "DRIVE_STEP";
            case Msg::DISK_INSERT:           return "DISK_INSERT";
            case Msg::DISK_EJECT:            return "DISK_EJECT";
            case Msg::DISK_PROTECTED:        return "DISK_PROTECTED";
            case Msg::DISK_MODIFIED:         return "DISK_MODIFIED";
            case Msg::FILE_FLASHED:          return "FILE_FLASHED";

            case Msg::MON_SETTING:           return "MON_SETTING";

            case Msg::CRT_ATTACHED:          return "CRT_ATTACHED";

            case Msg::SHAKING:               return "SHAKING";

            case Msg::SNAPSHOT_RESTORED:     return "SNAPSHOT_RESTORED";

            case Msg::DMA_DEBUG:             return "DMA_DEBUG";


            case Msg::SRV_STATE:             return "SRV_STATE";
            case Msg::SRV_RECEIVE:           return "SRV_RECEIVE";
            case Msg::SRV_SEND:              return "SRV_SEND";
        }
        return "???";
    }
};

//
// Structures
//

typedef struct { u16 pc; } CpuMsg;
typedef struct { i16 nr; i16 value; i16 volume; i16 pan; } DriveMsg;
typedef struct { isize line; i16 delay; } ScriptMsg;
typedef struct { void *snapshot; } SnapshotMsg;

typedef struct
{
    // Header
    Msg type;

    // Payload
    union {
        struct { i64 value; i64 value2; };
        CpuMsg cpu;
        DriveMsg drive;
        ScriptMsg script;
        SnapshotMsg snapshot;
    };

    // Optional text (may be null)
    const char *str;
}
Message;

// Stores a structured payload in a message (used by MsgQueue::put)
inline void setPayload(Message &msg, const CpuMsg &payload) { msg.cpu = payload; }
inline void setPayload(Message &msg, const DriveMsg &payload) { msg.drive = payload; }
inline void setPayload(Message &msg, const ScriptMsg &payload) { msg.script = payload; }
inline void setPayload(Message &msg, const SnapshotMsg &payload) { msg.snapshot = payload; }


//
// Signatures
//

typedef void Callback(const void *, Message, std::exception_ptr);

}
