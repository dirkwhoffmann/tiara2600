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

#include "config.h"
#include "Atari.h"

namespace tiara {

u8
StdCartridge::peek(u16 addr)
{
    return spy(addr);
}

u8
StdCartridge::spy(u16 addr) const
{
    // A 2K Rom appears twice in the 4K window
    assert(rom.size == 0x800 || rom.size == 0x1000);
    return rom[addr & (rom.size - 1)];
}

void
StdCartridge::execute()
{
    if (cs) {

        if (rw) {

            auto addr = atari.addrBus & (rom.size - 1);
            printf("Reading from %x -> %x \n", atari.addrBus, rom[addr]);
        }

        cs = 0;
    }
}

void
StdCartridge::endOfFrame()
{

}

}
