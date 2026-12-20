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
#include "LogicAnalyzer.h"
#include "Emulator.h"

namespace tiara {

LogicAnalyzer::LogicAnalyzer(Atari &ref) : SubComponent(ref)
{

}

const LaSignals *
LogicAnalyzer::getData(isize line) const
{
    assert(line < Texture::height);
    return data[line];
}

void
LogicAnalyzer::recordSignals()
{
    auto x = tia.x;
    auto y = tia.y;

    // Record signals
    data[y][x].addrBus = atari.addrBus;
    data[y][x].dataBus = atari.dataBus;
    data[y][x].strobe = (u8)tia.strobe;
    data[y][x].phi1 = tia.hc.phi1();
    data[y][x].phi2 = tia.hc.phi2();
    data[y][x].rdy = tia.rdy;
    data[y][x].sec = tia.sec.get();
    data[y][x].secl = tia.secl;
    data[y][x].hmc = (u8)tia.hmc;
    data[y][x].vsync = tia.vs;
    data[y][x].vblank = tia.vb;
    data[y][x].hblank = tia.hb.get();
    data[y][x].intim = pia.spyReg(u16(PIARegister::INTIM));
}

void
LogicAnalyzer::sofHandler(isize y)
{
    assert(y < Texture::height);
    
    beamtraps.sofHandler();

    // y can wrap over in the middle of a scanline. Copy the already recorded
    // part of the current line over to line 0.
    for (isize i = 0; i < tia.getX(); i++) data[0][i] = data[y][i];
}

void
LogicAnalyzer::eofHandler()
{

}

}
