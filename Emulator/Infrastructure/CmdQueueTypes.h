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

#include "JoystickTypes.h"
#include "AtariTypes.h"
#include "BasicTypes.h"
#include "Option.h"

namespace tiara {

//
// Enumerations
//

/// Emulator command
enum class Cmd : long
{
    NONE,                   ///< None

    // Emulator
    CONFIG,                 ///< Configure the emulator
    CONFIG_ALL,             ///< Configure the emulator
    HARD_RESET,             ///< Perform a hard reset
    SOFT_RESET,             ///< Perform a soft reset
    POWER_ON,               ///< Switch power on
    POWER_OFF,              ///< Switch power off
    RUN,                    ///< Start emulation
    PAUSE,                  ///< Pause emulation
    WARP_ON,                ///< Switch on warp mode
    WARP_OFF,               ///< Switch off warp mode
    TRACK_ON,               ///< Switch on track mode
    TRACK_OFF,              ///< Switch off track mode
    STEP_INTO,              ///< Execute the next instruction
    STEP_OVER,              ///< Execute until the next instruction is reached
    STEP_CYCLE,             ///< Execute a single cycle
    FINISH_LINE,            ///< Execute until the end of the current line
    FINISH_FRAME,           ///< Execute until the end of the current frame
    HALT,                   ///< Terminate the emulator thread
    CALL,                   ///< Run a function on the emulator thread

    // Atari
    SET_SLIDER,             ///< Operates a slider (console switch)
    INSPECTION_TARGET,      ///< Sets the auto-inspection component
    
    // CPU
    CPU_BRK,                ///< Let the CPU execute a BRK instruction
    CPU_NMI,                ///< Emulate an external expansion port NMI

    // Mouse
    MOUSE_MOVE_ABS,         ///< Signal a mouse movement (absolute)
    MOUSE_MOVE_REL,         ///< Signal a mouse movement (relative)
    MOUSE_EVENT,            ///< Signal a mouse button event

    // Joystick
    JOY_EVENT,              ///< Signal a joystick button event

    // RetroShell
    RSH_EXECUTE,            ///< Execute a script command

    // Host machine
    FOCUS                   ///< The emulator windows got or lost focus
};

struct CmdEnum : utl::Reflectable<CmdEnum, Cmd> {

    static constexpr long minVal = 0;
    static constexpr long maxVal = long(Cmd::FOCUS);

    static const char *prefix() { return "CMD"; }
    static const char *_key(Cmd value)
    {
        switch (value) {

            case Cmd::NONE:                  return "NONE";

            case Cmd::CONFIG:                return "CONFIG";
            case Cmd::CONFIG_ALL:            return "CONFIG_ALL";
            case Cmd::HARD_RESET:            return "HARD_RESET";
            case Cmd::SOFT_RESET:            return "SOFT_RESET";
            case Cmd::POWER_ON:              return "POWER_ON";
            case Cmd::POWER_OFF:             return "POWER_OFF";
            case Cmd::RUN:                   return "RUN";
            case Cmd::PAUSE:                 return "PAUSE";
            case Cmd::WARP_ON:               return "WARP_ON";
            case Cmd::WARP_OFF:              return "WARP_OFF";
            case Cmd::TRACK_ON:              return "TRACK_ON";
            case Cmd::TRACK_OFF:             return "TRACK_OFF";
            case Cmd::STEP_INTO:             return "STEP_INTO";
            case Cmd::STEP_OVER:             return "STEP_OVER";
            case Cmd::STEP_CYCLE:            return "STEP_CYCLE";
            case Cmd::FINISH_LINE:           return "FINISH_LINE";
            case Cmd::FINISH_FRAME:          return "FINISH_FRAME";
            case Cmd::HALT:                  return "HALT";
            case Cmd::CALL:                  return "CALL";

            case Cmd::SET_SLIDER:            return "SET_SLIDER";
            case Cmd::INSPECTION_TARGET:     return "INSPECTION_TARGET";

            case Cmd::CPU_BRK:               return "CPU_BRK";
            case Cmd::CPU_NMI:               return "CPU_NMI";

            case Cmd::MOUSE_MOVE_ABS:        return "MOUSE_MOVE_ABS";
            case Cmd::MOUSE_MOVE_REL:        return "MOUSE_MOVE_REL";
            case Cmd::MOUSE_EVENT:           return "MOUSE_EVENT";

            case Cmd::JOY_EVENT:             return "JOY_EVENT";

            case Cmd::RSH_EXECUTE:           return "RSH_EXECUTE";

            case Cmd::FOCUS:                 return "FOCUS";

        }
        return "???";
    }
};

//
// Structures
//

typedef struct
{
    Opt option;
    i64 value;
    isize id;
}
ConfigCmd;

typedef struct
{
    u8 keycode;
    double delay;
}
KeyCmd;

typedef struct
{
    isize port;
    double x;
    double y;
}
CoordCmd;

typedef struct
{
    isize port;
    GamePadAction action;
}
GamePadCmd;

typedef struct
{
    void *tape;
}
TapeCmd;

typedef struct
{
    Slider slider;
    bool value;
    double delay;
}
SliderCmd;

typedef struct
{
    const char *command;
}
ShellCmd;

struct Command
{
    // Header
    Cmd type;

    // Payload
    union {

        struct { i64 value; i64 value2; };
        SliderCmd slider;
        ConfigCmd config;
        CoordCmd coord;
        GamePadCmd action;
        KeyCmd key;
        ShellCmd shell;
        TapeCmd tape;
    };

    const char *str = nullptr;           ///< Attached string (may be null)

    Command() { }
    Command(Cmd type, i64 v1 = 0, i64 v2 = 0) : type(type), value(v1), value2(v2) { }
    Command(Cmd type, const SliderCmd &cmd) : type(type), slider(cmd) { }
    Command(Cmd type, const ConfigCmd &cmd) : type(type), config(cmd) { }
    Command(Cmd type, const CoordCmd &cmd) : type(type), coord(cmd) { }
    Command(Cmd type, const GamePadCmd &cmd) : type(type), action(cmd) { }
    Command(Cmd type, const KeyCmd &cmd) : type(type), key(cmd) { }
    Command(Cmd type, const ShellCmd &cmd) : type(type), shell(cmd) { }
    Command(Cmd type, const TapeCmd &cmd) : type(type), tape(cmd) { }
};

}
