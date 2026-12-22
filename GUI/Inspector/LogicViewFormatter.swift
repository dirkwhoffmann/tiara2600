// -----------------------------------------------------------------------------
// This file is part of Tiara2600
//
// Copyright (C) Dirk W. Hoffmann. www.dirkwhoffmann.de
// Licensed under the GNU General Public License v3
//
// See https://www.gnu.org for license information
// -----------------------------------------------------------------------------

// import Cocoa

class LogicViewFormatter {

    var hex = false

    func string(from value: Int, bitWidth: Int) -> String {

        return hex ? String(format: "%0*X", (bitWidth + 3) / 4, value) : String(value)
    }
}
