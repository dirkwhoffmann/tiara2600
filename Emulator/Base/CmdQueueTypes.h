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
enum_long(CMD_TYPE)
{
    CMD_NONE,                   ///< None

    // Emulator
    CMD_CONFIG,                 ///< Configure the emulator
    CMD_CONFIG_ALL,             ///< Configure the emulator
    CMD_HARD_RESET,             ///< Perform a hard reset
    CMD_SOFT_RESET,             ///< Perform a soft reset
    CMD_POWER_ON,               ///< Switch power on
    CMD_POWER_OFF,              ///< Switch power off
    CMD_RUN,                    ///< Start emulation
    CMD_PAUSE,                  ///< Pause emulation
    CMD_WARP_ON,                ///< Switch on warp mode
    CMD_WARP_OFF,               ///< Switch off warp mode
    CMD_TRACK_ON,               ///< Switch on track mode
    CMD_TRACK_OFF,              ///< Switch off track mode
    CMD_STEP_INTO,              ///< Execute the next instruction
    CMD_STEP_OVER,              ///< Execute until the next instruction is reached
    CMD_STEP_CYCLE,             ///< Execute a single cycle
    CMD_FINISH_LINE,            ///< Execute until the end of the current line
    CMD_FINISH_FRAME,           ///< Execute until the end of the current frame
    CMD_CALL,                   ///< Run a function on the emulator thread

    // Atari
    CMD_SET_SLIDER,             ///< Operates a slider (console switch)
    CMD_INSPECTION_TARGET,      ///< Sets the auto-inspection component
    
    // CPU
    CMD_CPU_BRK,                ///< Let the CPU execute a BRK instruction
    CMD_CPU_NMI,                ///< Emulate an external expansion port NMI

    // Mouse
    CMD_MOUSE_MOVE_ABS,         ///< Signal a mouse movement (absolute)
    CMD_MOUSE_MOVE_REL,         ///< Signal a mouse movement (relative)
    CMD_MOUSE_EVENT,            ///< Signal a mouse button event

    // Joystick
    CMD_JOY_EVENT,              ///< Signal a joystick button event

    // RetroShell
    CMD_RSH_EXECUTE,            ///< Execute a script command

    // Host machine
    CMD_FOCUS                   ///< The emulator windows got or lost focus
};
typedef CMD_TYPE Cmd;

struct CmdEnum : utl::Reflectable<CmdEnum, Cmd> {

    static constexpr long minVal = 0;
    static constexpr long maxVal = CMD_FOCUS;

    static const char *prefix() { return "CMD"; }
    static const char *_key(long value)
    {
        switch (value) {

            case CMD_NONE:                  return "NONE";

            case CMD_CONFIG:                return "CONFIG";
            case CMD_CONFIG_ALL:            return "CONFIG_ALL";
            case CMD_HARD_RESET:            return "HARD_RESET";
            case CMD_SOFT_RESET:            return "SOFT_RESET";
            case CMD_POWER_ON:              return "POWER_ON";
            case CMD_POWER_OFF:             return "POWER_OFF";
            case CMD_RUN:                   return "RUN";
            case CMD_PAUSE:                 return "PAUSE";
            case CMD_WARP_ON:               return "WARP_ON";
            case CMD_WARP_OFF:              return "WARP_OFF";
            case CMD_TRACK_ON:              return "TRACK_ON";
            case CMD_TRACK_OFF:             return "TRACK_OFF";
            case CMD_STEP_INTO:             return "STEP_INTO";
            case CMD_STEP_OVER:             return "STEP_OVER";
            case CMD_STEP_CYCLE:            return "STEP_CYCLE";
            case CMD_FINISH_LINE:           return "FINISH_LINE";
            case CMD_FINISH_FRAME:          return "FINISH_FRAME";
            case CMD_CALL:                  return "CALL";

            case CMD_SET_SLIDER:            return "SET_SLIDER";
            case CMD_INSPECTION_TARGET:     return "INSPECTION_TARGET";

            case CMD_CPU_BRK:               return "CPU_BRK";
            case CMD_CPU_NMI:               return "CPU_NMI";

            case CMD_MOUSE_MOVE_ABS:        return "MOUSE_MOVE_ABS";
            case CMD_MOUSE_MOVE_REL:        return "MOUSE_MOVE_REL";
            case CMD_MOUSE_EVENT:           return "MOUSE_EVENT";

            case CMD_JOY_EVENT:             return "JOY_EVENT";

            case CMD_RSH_EXECUTE:           return "RSH_EXECUTE";

            case CMD_FOCUS:                 return "FOCUS";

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
