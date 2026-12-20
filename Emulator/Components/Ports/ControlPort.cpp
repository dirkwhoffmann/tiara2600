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

#include "tiaraconfig.h"
#include "ControlPort.h"
#include "Atari.h"
#include "utl/io.h"

namespace tiara {

void
ControlPort::execute()
{
    switch (device) {
            
        case ControlPortDevice::MOUSE:    break;
        case ControlPortDevice::JOYSTICK: joystick.eofHandler(); break;

        default:
            break;
    }
}

void
ControlPort::updateControlPort()
{
    // if (device == ControlPortDevice::MOUSE) mouse.updateControlPort();
}

u8
ControlPort::getPiaBits() const
{
    switch (device) {
            
        case ControlPortDevice::JOYSTICK: return joystick.getPiaBits();
        case ControlPortDevice::PADDLE:   return paddle.getPiaBits();

        default:
            return 0xFF;
    }
}

u8
ControlPort::getTiaBits() const
{
    switch (device) {

        case ControlPortDevice::JOYSTICK: return joystick.getTiaBits();

        default:
            return 0xFF;
    }
}

i32
ControlPort::getPotRate(isize nr) const
{
    switch (device) {

        case ControlPortDevice::PADDLE:   return paddle.getPotRate(nr);

        default:
            return 0;
    }
}

void
ControlPort::updatePotX()
{
    switch (device) {

        // case ControlPortDevice::MOUSE: mouse.updatePotX(); break;

        default:
            break;
    }
}

void
ControlPort::updatePotY()
{
    switch (device) {

        // case ControlPortDevice::MOUSE: mouse.updatePotY(); break;

        default:
            break;
    }
}

u8
ControlPort::readPotX() const
{
    switch (device) {

        // case ControlPortDevice::MOUSE: return mouse.readPotX();

        default:
            return 0xFF;
    }
}

u8
ControlPort::readPotY() const
{
    switch (device) {

        // case ControlPortDevice::MOUSE: return mouse.readPotY();

        default:
            return 0xFF;
    }
}

void
ControlPort::processCommand(const Command &cmd)
{
    switch (cmd.type) {

        case Cmd::JOY_EVENT:

            // Paddles can be operated with a joystick or the keyboard, too
            if (device == ControlPortDevice::PADDLE) {
                paddle.processJoystickEvent(cmd.action.action);
            } else {
                joystick.trigger(cmd.action.action);
            }
            break;

        case Cmd::MOUSE_MOVE_REL:    paddle.processMouseMove(cmd.coord.x, cmd.coord.y); break;
        case Cmd::MOUSE_EVENT:       paddle.processMouseEvent(cmd.action.action); break;

        case Cmd::MOUSE_MOVE_ABS:

            // Absolute coordinates are not supported
            break;

        default:
            fatalError;
    }
}

}
