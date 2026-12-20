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
#include "Paddle.h"
#include "Emulator.h"
// #include "utl/io.h"

namespace tiara {

Paddle::Paddle(Atari& ref, ControlPort& pref) : SubComponent(ref, pref.objid), port(pref)
{
};

void 
Paddle::setButton(isize nr, bool value)
{
    assert(nr == 0 || nr == 1);

    button[nr] = value;
    pia.updatePA();
}

void 
Paddle::setPosXY(isize nr, double x, double y)
{
    assert(nr == 0 || nr == 1);
    assert(x >= -1.0 && x <= 1.0);
    assert(y >= -1.0 && y <= 1.0);

    switch (config.orientation) {

        case PaddleOrientation::HORIZONTAL:         pos[nr] = x; break;
        case PaddleOrientation::HORIZONTAL_FLIPPED: pos[nr] = x; break;
        case PaddleOrientation::VERTICAL:           pos[nr] = y; break;
        case PaddleOrientation::VERTICAL_FLIPPED:   pos[nr] = y; break;

        default:
            fatalError;
    }
}

void 
Paddle::setPosDxDy(isize nr, double x, double y)
{
    assert(nr == 0 || nr == 1);

    switch (config.orientation) {

        case PaddleOrientation::HORIZONTAL:         pos[nr] -= x; break;
        case PaddleOrientation::HORIZONTAL_FLIPPED: pos[nr] += x; break;
        case PaddleOrientation::VERTICAL:           pos[nr] += y; break;
        case PaddleOrientation::VERTICAL_FLIPPED:   pos[nr] -= y; break;

        default:
            fatalError;
    }

    if (pos[nr] < -1.0) pos[nr] = -1.0;
    if (pos[nr] > 1.0) pos[nr] = 1.0;
}

void
Paddle::processMouseMove(double dx, double dy)
{
    /* The GUI scales the coordinates such that the window is 102400 units
     * wide. With this factor, moving the mouse by half the window width turns
     * the knob from one end to the other.
     */
    constexpr double scale = 2.0 / 51200.0;

    setPosDxDy(0, dx * scale, dy * scale);
    port.device = ControlPortDevice::PADDLE;
}

void
Paddle::processMouseEvent(GamePadAction action)
{
    port.device = ControlPortDevice::PADDLE;

    switch (action) {

        case GamePadAction::PRESS_LEFT:    setButton(0, true); break;
        case GamePadAction::RELEASE_LEFT:  setButton(0, false); break;
        case GamePadAction::PRESS_RIGHT:   setButton(1, true); break;
        case GamePadAction::RELEASE_RIGHT: setButton(1, false); break;

        default:
            break;
    }
}

void
Paddle::processJoystickEvent(GamePadAction action)
{
    switch (action) {

        case GamePadAction::PULL_LEFT:     turn = 1; break;
        case GamePadAction::PULL_RIGHT:    turn = -1; break;
        case GamePadAction::RELEASE_X:
        case GamePadAction::RELEASE_XY:    turn = 0; break;
        case GamePadAction::PRESS_FIRE:    setButton(0, true); break;
        case GamePadAction::RELEASE_FIRE:  setButton(0, false); break;

        default:
            break;
    }
}

void
Paddle::eofHandler()
{
    // It takes about a second to turn the knob from one end to the other
    if (turn) pos[0] = std::clamp(pos[0] + 0.03 * double(turn), -1.0, 1.0);
}

u8
Paddle::getPiaBits() const
{
    u8 result = 0xFF;

    // The buttons are wired to the pins for right and left
    isize shift = objid == 0 ? 4 : 0;

    if (button[0]) CLR_BIT(result, shift + 3);
    if (button[1]) CLR_BIT(result, shift + 2);

    return result;
}

i32
Paddle::getPotRate(isize nr) const
{
    assert(nr == 0 || nr == 1);

    // Scanlines needed to charge the capacitor via the highest resistance
    constexpr double maxLines = 380.0;

    // The resistance decreases if the knob is turned to the right
    auto lines = std::max(1.0, maxLines * (1.0 + pos[nr]) / 2.0);

    return i32(double(POT_CHARGED) / lines) + 1;
}

bool
Paddle::detectShakeXY(double x, double y)
{
    if (config.shakeDetection && shakeDetector.isShakingAbs(x)) {
        msgQueue.put(Msg::SHAKING);
        return true;
    }
    return false;
}

bool
Paddle::detectShakeDxDy(double dx, double dy)
{
    if (config.shakeDetection && shakeDetector.isShakingRel(dx)) {
        msgQueue.put(Msg::SHAKING);
        return true;
    }
    return false;
}

bool
ShakeDetector::isShakingAbs(double newx)
{
    return isShakingRel(newx - x);
}

bool
ShakeDetector::isShakingRel(double dx) {

    // Accumulate the travelled distance
    x += dx;
    dxsum += abs(dx);

    // Check for a direction reversal
    if (dx * dxsign < 0) {

        u64 dt = utl::Time::now().asNanoseconds() - lastTurn;
        dxsign = -dxsign;

        // A direction reversal is considered part of a shake, if the
        // previous reversal happened a short while ago.
        if (dt < 400 * 1000 * 1000) {

            // Eliminate jitter by demanding that the mouse has travelled
            // a long enough distance.
            if (dxsum > 400) {

                dxturns += 1;
                dxsum = 0;

                // Report a shake if the threshold has been reached.
                if (dxturns > 3) {

                    // printf("Mouse shake detected\n");
                    lastShake = utl::Time::now().asNanoseconds();
                    dxturns = 0;
                    return true;
                }
            }

        } else {

            // Time out. The user is definitely not shaking the mouse.
            // Let's reset the recorded movement histoy.
            dxturns = 0;
            dxsum = 0;
        }

        lastTurn = utl::Time::now().asNanoseconds();
    }

    return false;
}

}
