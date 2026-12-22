// -----------------------------------------------------------------------------
// This file is part of Tiara2600
//
// Copyright (C) Dirk W. Hoffmann. www.dirkwhoffmann.de
// Licensed under the GNU General Public License v3
//
// See https://www.gnu.org for license information
// -----------------------------------------------------------------------------

import Foundation

/* Detects a shaking mouse by counting direction reversals of the horizontal
 * movement. A reversal counts if the previous one happened less than 400 ms
 * ago and the mouse has travelled far enough in between (to eliminate
 * jitter). More than three counted reversals in a row make a shake.
 */
struct ShakeDetector {

    // Distance travelled since the last counted reversal
    private var dxsum = 0.0

    // Direction (1 or -1)
    private var dxsign = 1.0

    // Number of counted reversals
    private var dxturns = 0

    // Time of the latest reversal in nanoseconds
    private var lastTurn: UInt64 = 0

    mutating func isShaking(dx: Double) -> Bool {

        // Accumulate the travelled distance
        dxsum += abs(dx)

        // Only direction reversals matter
        if dx * dxsign >= 0 { return false }

        let now = DispatchTime.now().uptimeNanoseconds
        let dt = now &- lastTurn
        dxsign = -dxsign
        lastTurn = now

        // A reversal belongs to a shake if the previous one was a short while ago
        if dt >= 400 * 1000 * 1000 {

            // Time out. The user is not shaking the mouse
            dxturns = 0
            dxsum = 0
            return false
        }

        // Eliminate jitter by demanding a long enough travel
        if dxsum <= 400 { return false }

        dxsum = 0
        dxturns += 1
        if dxturns <= 3 { return false }

        dxturns = 0
        return true
    }
}
