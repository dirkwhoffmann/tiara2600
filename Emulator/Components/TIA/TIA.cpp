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
#include "TIA.h"
#include "Emulator.h"

namespace tiara {

isize
TIA::diff(isize y, isize x)
{
    return (y - this->y) * TIA_CYCLES_PER_LINE + (x - this->x);
}

u32 *
TIA::getTexture() const
{
    return emuTexture == emuTexture1 ? emuTexture2 : emuTexture1;
}

u32 *
TIA::getDmaTexture() const
{
    return dmaTexture == dmaTexture1 ? dmaTexture2 : dmaTexture1;
}

void
TIA::resetEmuTexture(isize nr)
{
    assert(nr == 1 || nr == 2);

    if (nr == 1) { resetTexture(emuTexture1); }
    if (nr == 2) { resetTexture(emuTexture2); }
}

void
TIA::resetDmaTexture(isize nr)
{
    assert(nr == 1 || nr == 2);

    u32 *p = nr == 1 ? dmaTexture1 : dmaTexture2;

    for (isize i = 0; i < Texture::height * Texture::width; i++) {
        p[i] = 0xFF000000;
    }
}

void
TIA::resetTexture(u32 *p)
{
    // Draw a checkerboard pattern
    for (isize y = 0; y < Texture::height; y++) {

        for (isize x = 0; x < Texture::width; x++) {

            isize pos = y * Texture::width + x;
            p[pos] = (y / 4) % 2 == (x / 3) % 2 ? 0xFF222222 : 0xFF444444;
        }
    }
}

void
TIA::drawPixel(isize x, isize y, u32 color)
{
    assert(x < Texture::width);
    assert(y < Texture::height);

    emuTexture[y * Texture::width + x] = color;
}

void
TIA::drawDebugPixel(isize x, isize y, u32 color)
{
    assert(x < Texture::width);
    assert(y < Texture::height);

    dmaTexture[y * Texture::width + x] = color;
}

u8
TIA::peek(u16 addr)
{
    return spy(addr);
}

u8
TIA::spy(u16 addr) const
{
    return spy(TIARegister((addr & 0x0F) | 0x30));
}

u8
TIA::spy(TIARegister reg) const
{
    auto setCX = [&](u8 val) { return u8((val & 0xC0) | (atari.dataBus & 0x3F)); };
    auto mask = [&]() { return cx & config.collMask; };

    switch (reg) {

        case TIARegister::VSYNC:     return vs;
        case TIARegister::VBLANK:    return vblank;
        case TIARegister::WSYNC:     return strobe == reg ? 1 : 0;
        case TIARegister::RSYNC:     return strobe == reg ? 1 : 0;
        case TIARegister::NUSIZ0:    return (u8)p0.getNUSIZ();
        case TIARegister::NUSIZ1:    return (u8)p1.getNUSIZ();
        case TIARegister::COLUP0:    return colup0;
        case TIARegister::COLUP1:    return colup1;
        case TIARegister::COLUPF:    return colupf;
        case TIARegister::COLUBK:    return colubk;
        case TIARegister::CTRLPF:    return ctrlpf;
        case TIARegister::REFP0:     return p0.getREFP();
        case TIARegister::REFP1:     return p1.getREFP();
        case TIARegister::PF0:       return pf.spyPF0();
        case TIARegister::PF1:       return pf.spyPF1();
        case TIARegister::PF2:       return pf.spyPF2();
        case TIARegister::RESP0:     return strobe == reg ? 1 : 0;
        case TIARegister::RESP1:     return strobe == reg ? 1 : 0;
        case TIARegister::RESM0:     return strobe == reg ? 1 : 0;
        case TIARegister::RESM1:     return strobe == reg ? 1 : 0;
        case TIARegister::RESBL:     return strobe == reg ? 1 : 0;
        case TIARegister::AUDC0:     return audio[0].getAUDC();
        case TIARegister::AUDC1:     return audio[1].getAUDC();
        case TIARegister::AUDF0:     return audio[0].getAUDF();
        case TIARegister::AUDF1:     return audio[1].getAUDF();
        case TIARegister::AUDV0:     return audio[0].getAUDV();
        case TIARegister::AUDV1:     return audio[1].getAUDV();
        case TIARegister::GRP0:      return p0.getGRP();
        case TIARegister::GRP1:      return p1.getGRP();
        case TIARegister::ENAM0:     return m0.spyENAM();
        case TIARegister::ENAM1:     return m1.spyENAM();
        case TIARegister::ENABL:     return bl.spyENABL();
        case TIARegister::HMP0:      return p0ec.spyHM();
        case TIARegister::HMP1:      return p1ec.spyHM();
        case TIARegister::HMM0:      return m0ec.spyHM();
        case TIARegister::HMM1:      return m1ec.spyHM();
        case TIARegister::HMBL:      return blec.spyHM();
        case TIARegister::VDELP0:    return p0.getVDELP();
        case TIARegister::VDELP1:    return p1.getVDELP();
        case TIARegister::VDELBL:    return bl.spyVDELBL();
        case TIARegister::RESMP0:    return m0.spyRESMP();
        case TIARegister::RESMP1:    return m1.spyRESMP();
        case TIARegister::HMOVE:     return strobe == reg ? 1 : 0;
        case TIARegister::HMCLR:     return strobe == reg ? 1 : 0;
        case TIARegister::CXCLR:     return strobe == reg ? 1 : 0;

        case TIARegister::CXM0P:     return setCX(u8(mask() << 6));
        case TIARegister::CXM1P:     return setCX(u8(mask() << 4));
        case TIARegister::CXP0FB:    return setCX(u8(mask() << 2));
        case TIARegister::CXP1FB:    return setCX(u8(mask() << 0));
        case TIARegister::CXM0FB:    return setCX(u8(mask() >> 2));
        case TIARegister::CXM1FB:    return setCX(u8(mask() >> 4));
        case TIARegister::CXBLPF:    return setCX(u8(mask() >> 6));
        case TIARegister::CXPPMM:    return setCX(u8(mask() >> 8));
        case TIARegister::INPT0:     return inpt[0] | (atari.dataBus & 0x3F);
        case TIARegister::INPT1:     return inpt[1] | (atari.dataBus & 0x3F);
        case TIARegister::INPT2:     return inpt[2] | (atari.dataBus & 0x3F);
        case TIARegister::INPT3:     return inpt[3] | (atari.dataBus & 0x3F);
        case TIARegister::INPT4:     return inpt[4] | (atari.dataBus & 0x3F);
        case TIARegister::INPT5:     return inpt[5] | (atari.dataBus & 0x3F);

        default:

            logmsg(LOG_TIA_REG,
                  "Ignoring READ from TIA register %lx (%s)\n", reg, TIARegisterEnum::key(reg));

            // The TIA does not drive the lower data lines
            return atari.dataBus & 0x3F;
    }
}

void
TIA::poke(TIARegister reg, u8 val)
{
    if (config.lockMask & (1LL << long(reg))) {

        logmsg(LOG_TIA_REG, "Blocking write to %s\n", TIARegisterEnum::key(reg));
        return;
    }

    if (config.watchMask & (1LL << long(reg))) {

        atari.signalWatchpoint();
        logmsg(LOG_TIA_REG, "Interrupting write to %s\n", TIARegisterEnum::key(reg));
        return;
    }

    logmsg(LOG_TIA_REG, "%s = %02X\n", TIARegisterEnum::key(reg), val);

    dataBus = val;
    xray.reg = reg;

    switch(reg) {

        case TIARegister::VSYNC:

            vsedge = RISING_EDGE(vs, val & 0x02);
            vs = val & 0x02;
            break;

        case TIARegister::VBLANK:    strobe = reg; break;
        case TIARegister::WSYNC:     strobe = reg; break;
        case TIARegister::RSYNC:     strobe = reg; break;
        case TIARegister::NUSIZ0:    strobe = reg; break;
        case TIARegister::NUSIZ1:    strobe = reg; break;

        case TIARegister::COLUP0:

            colup0 = val & 0b11111110;
            rgba[isize(TIAColor::P0)] = monitor.getColor(colup0 >> 1);
            break;

        case TIARegister::COLUP1:

            colup1 = val & 0b11111110;
            rgba[isize(TIAColor::P1)] = monitor.getColor(colup1 >> 1);
            break;

        case TIARegister::COLUPF:

            colupf = val & 0b11111110;
            rgba[isize(TIAColor::PF)] = monitor.getColor(colupf >> 1);
            break;

        case TIARegister::COLUBK:

            colubk = val & 0b11111110;
            rgba[isize(TIAColor::BK)] = monitor.getColor(colubk >> 1);
            break;

        case TIARegister::CTRLPF:

            ctrlpf = val & 0b00110111;
            score = !!GET_BIT(val, 1);
            pfp = !!GET_BIT(val, 2);
            pf.setREF(val & 0b00000001);
            bl.pokeCTLRPF(val);
            break;

        case TIARegister::REFP0:     p0.pokeREFP(val); break;
        case TIARegister::REFP1:     p1.pokeREFP(val); break;
        case TIARegister::PF0:       pf.setPF0(val); break;
        case TIARegister::PF1:       pf.setPF1(val); break;
        case TIARegister::PF2:       pf.setPF2(val); break;
        case TIARegister::RESP0:     strobe = reg; break;
        case TIARegister::RESP1:     strobe = reg; break;
        case TIARegister::RESM0:     strobe = reg; break;
        case TIARegister::RESM1:     strobe = reg; break;
        case TIARegister::RESBL:     strobe = reg; break;

        case TIARegister::AUDC0:     audio[0].pokeAUDC(val); break;
        case TIARegister::AUDC1:     audio[1].pokeAUDC(val); break;
        case TIARegister::AUDF0:     audio[0].pokeAUDF(val); break;
        case TIARegister::AUDF1:     audio[1].pokeAUDF(val); break;
        case TIARegister::AUDV0:     audio[0].pokeAUDV(val); break;
        case TIARegister::AUDV1:     audio[1].pokeAUDV(val); break;

        case TIARegister::GRP0:      strobe = reg; break;
        case TIARegister::GRP1:      strobe = reg; break;
        case TIARegister::ENAM0:     m0.pokeENAM(val); break;
        case TIARegister::ENAM1:     m1.pokeENAM(val); break;
        case TIARegister::ENABL:     bl.pokeENABL(val); break;
        case TIARegister::HMP0:      strobe = reg; break;
        case TIARegister::HMP1:      strobe = reg; break;
        case TIARegister::HMM0:      strobe = reg; break;
        case TIARegister::HMM1:      strobe = reg; break;
        case TIARegister::HMBL:      strobe = reg; break;
        case TIARegister::VDELP0:    p0.pokeVDELP(val); break;
        case TIARegister::VDELP1:    p1.pokeVDELP(val); break;
        case TIARegister::VDELBL:    bl.pokeVDELBL(val); break;
        case TIARegister::RESMP0:    m0.pokeRESMP(val); break;
        case TIARegister::RESMP1:    m1.pokeRESMP(val); break;
        case TIARegister::HMOVE:     strobe = reg; break;

        case TIARegister::HMCLR:

            blec.setHM(0);
            p0ec.setHM(0);
            p1ec.setHM(0);
            m0ec.setHM(0);
            m1ec.setHM(0);
            break;

        case TIARegister::CXCLR:

            cx = 0;
            break;

        case TIARegister::CXM0P:
        case TIARegister::CXM1P:
        case TIARegister::CXP0FB:
        case TIARegister::CXP1FB:
        case TIARegister::CXM0FB:
        case TIARegister::CXM1FB:
        case TIARegister::CXBLPF:
        case TIARegister::CXPPMM:
        case TIARegister::INPT0:
        case TIARegister::INPT1:
        case TIARegister::INPT2:
        case TIARegister::INPT3:
        case TIARegister::INPT4:
        case TIARegister::INPT5:

            xfiles("Write to read-only TIA register %s\n", TIARegisterEnum::key(reg));
            break;

        default:
            xfiles("Write to unmapped TIA register %s\n", TIARegisterEnum::key(reg));

    }
}

void
TIA::updateInpt()
{
    inpt[4] = inptLatched ? inpt[4] : 0x80;
    inpt[4] &= port1.getTiaBits();

    inpt[5] = inptLatched ? inpt[5] : 0x80;
    inpt[5] &= port2.getTiaBits();
}

void
TIA::updatePots()
{
    /* Each input is connected to a capacitor. The game discharges all of them
     * by setting the highest bit in VBLANK. After clearing this bit, they are
     * charged via the paddles. The game counts the lines until the input is seen
     * as 1.
     */
    for (isize i = 0; i < 4; i++) {

        auto rate = (i < 2 ? port1 : port2).getPotRate(i & 1);

        charge[i] = (vblank & 0x80) ? 0 : std::clamp(charge[i] + rate, 0, POT_CHARGED);
        inpt[i] = charge[i] == POT_CHARGED ? 0x80 : 0x00;
    }
}

template <bool fastPath> void
TIA::execute()
{
    // Count the cycles in which WSYNC has held the CPU's RDY line low
    frameCycles++;
    if (!rdy) haltCycles++;

    // Cycle 0
    hc.execute(true, strobe == TIARegister::RSYNC);
    hc.phi1() ? execute <fastPath, 1, 0> (0) :
    hc.phi2() ? execute <fastPath, 0, 1> (0) : execute <fastPath, 0, 0> (0);

    // Cycle 1
    hc.execute(true, strobe == TIARegister::RSYNC);
    hc.phi1() ? execute <fastPath, 1, 0> (1) :
    hc.phi2() ? execute <fastPath, 0, 1> (1) : execute <fastPath, 0, 0> (1);

    strobe = TIARegister::VOID;

    // Cycle 2
    hc.execute(true, strobe == TIARegister::RSYNC);
    hc.phi1() ? execute <fastPath, 1, 0> (2) :
    hc.phi2() ? execute <fastPath, 0, 1> (2) : execute <fastPath, 0, 0> (2);

    xray.reg = TIARegister::VOID;

    // VSYNC logic
    if (vsedge) { atari.eofHandler(); }
}
template void TIA::execute<false>();
template void TIA::execute<true>();

template <bool fastPath, bool phi1, bool phi2> void
TIA::execute(isize cycle)
{
    //
    // SHB logic (Start HBlank)
    //

    bool shb = hc.res;

    if (phi2 && shb) {

        // Fill up the line if it was cut short by RSYNC
        for (; x < Texture::width; x++) {
            emuTexture[y * Texture::width + x] = 0xFF000000;
        }

        x = 0;
        y++;

        // Force a VSYNC event if have reached the texure end
        if (y == Texture::height) {

            logmsg(LOG_TIA, "Emergency VSYNC\n");
            y = 0;
            vsedge = true;
        }
    }


    //
    // HM logic (Horizontal Motion)
    //
    //             ---             ---             ---
    //     Phi2   | 1 | 0   0   0 | 1 | 0   0   0 | 1 | 0   0   0
    //                 -----------     -----------    ------------
    //             ---------------
    //     SEC    | 1   1   1   1 | 0   0   0   0   0   0   0   0
    //                             -------------------------------
    //
    //     HMC     <0> <0> <0> <0> <1> <1> <1> <1> <2> <2> <2> <2>
    //
    //                             ... <15> <15> <15> <15> <0> <0> <0> <0> ...

    if (phi2 && (hmc > 0 || sec.get())) hmc = (hmc + 1) & 0xF;


    //
    // Extra-clocking logic
    //

    sec.execute <fastPath, phi1, phi2> (strobe == TIARegister::HMOVE);

    if (sec.get()) {

        // Latch the SEC signal
        secl = true;

        // Emulate the extra-clocking logic
        blec.execute <fastPath, phi1, phi2> (true, hmc);
        m0ec.execute <fastPath, phi1, phi2> (true, hmc);
        m1ec.execute <fastPath, phi1, phi2> (true, hmc);
        p0ec.execute <fastPath, phi1, phi2> (true, hmc);
        p1ec.execute <fastPath, phi1, phi2> (true, hmc);

    } else {

        // Reset the SEC latch at the beginning of the horizontal blank area
        secl &= !shb;

        // Emulate the extra-clocking logic
        blec.execute <fastPath, phi1, phi2> (false, hmc);
        m0ec.execute <fastPath, phi1, phi2> (false, hmc);
        m1ec.execute <fastPath, phi1, phi2> (false, hmc);
        p0ec.execute <fastPath, phi1, phi2> (false, hmc);
        p1ec.execute <fastPath, phi1, phi2> (false, hmc);
    }


    //
    // HB logic (Horizontal Blank)
    //

    hb.execute(phi1, phi2, hc.current == (secl ? 18 : 16), shb);
    auto motck = hb.get();


    //
    // RDY logic
    //

    // The start of a new line has priority over WSYNC
    if (bool value = shb || (rdy && strobe != TIARegister::WSYNC); value != rdy) {

        rdy = value;
        rdy ? cpu.releaseRdyLine(1) : cpu.pullDownRdyLine(1);
    }


    //
    // Audio logic
    //

    if (phi2) {

        if (hc.current == 0) updatePots();

        if (hc.current == 9 || hc.current == 37) {

            audio[0].execute();
            audio[1].execute();
        }
    }


    //
    // Playfield logic
    //

    pf.execute <fastPath, phi1, phi2> (*this, hc.current);


    //
    // TIA objects (extra cycles)
    //

    auto blecEnabled = phi1 && blec.enabled();
    auto m0ecEnabled = phi1 && m0ec.enabled();
    auto m1ecEnabled = phi1 && m1ec.enabled();
    auto p0ecEnabled = phi1 && p0ec.enabled();
    auto p1ecEnabled = phi1 && p1ec.enabled();

    if (blecEnabled) bl.execute(true, strobe == TIARegister::RESBL);
    if (m0ecEnabled) m0.execute(true, strobe == TIARegister::RESM0, p0);
    if (m1ecEnabled) m1.execute(true, strobe == TIARegister::RESM1, p1);
    if (p0ecEnabled) p0.execute(true, strobe == TIARegister::RESP0);
    if (p1ecEnabled) p1.execute(true, strobe == TIARegister::RESP1);


    //
    // Drawing and collison detection
    //

    assert(y < Texture::height);

    u32 texel = 0xFF000000;
    isize index = 0;
    TIAColor color = TIAColor::BK;

    if (!vb) {

        index =
        (pf.get() ? (1 << int(TIAObject::PF)) : 0) |
        (bl.get() ? (1 << int(TIAObject::BL)) : 0) |
        (m0.get() ? (1 << int(TIAObject::M0)) : 0) |
        (m1.get() ? (1 << int(TIAObject::M1)) : 0) |
        (p0.get() ? (1 << int(TIAObject::P0)) : 0) |
        (p1.get() ? (1 << int(TIAObject::P1)) : 0) ;

        cx |= collisonTable[index];

        if (hb.get()) {

            color = colorTable[pfp][score][x >= 148][index];
            assert(isize(color) >= 0 && isize(color) < 4);

            texel = rgba[isize(color)];
        }
    }

    // Strobing RSYNC at the end of a line makes it a little longer
    if (x < Texture::width) {

        emuTexture[y * Texture::width + x] = texel;
        if (xray.isActive()) xray.record(xray.capture(index, color));
    }


    //
    // TIA objects (normal cycles)
    //

    blecEnabled = phi1 && blec.enabled();
    m0ecEnabled = phi1 && m0ec.enabled();
    m1ecEnabled = phi1 && m1ec.enabled();
    p0ecEnabled = phi1 && p0ec.enabled();
    p1ecEnabled = phi1 && p1ec.enabled();

    bl.execute(motck && !blecEnabled, strobe == TIARegister::RESBL);
    m0.execute(motck && !m0ecEnabled, strobe == TIARegister::RESM0, p0);
    m1.execute(motck && !m1ecEnabled, strobe == TIARegister::RESM1, p1);
    p0.execute(motck && !p0ecEnabled, strobe == TIARegister::RESP0);
    p1.execute(motck && !p1ecEnabled, strobe == TIARegister::RESP1);


    //
    // Strobes
    //

    if (cycle == 0) {

        switch (strobe) {

            case TIARegister::VBLANK:

                vblank = atari.dataBus & 0b11000010;

                vb = atari.dataBus & 0x02;
                inptLatched = atari.dataBus & 0x40;
                updateInpt();
                break;

            case TIARegister::NUSIZ0:    p0.pokeNUSIZ(dataBus); m0.pokeNUSIZ(dataBus); break;
            case TIARegister::NUSIZ1:    p1.pokeNUSIZ(dataBus); m1.pokeNUSIZ(dataBus); break;
            case TIARegister::GRP0:      p0.pokeGRP(dataBus); p1.vshift(); break;
            case TIARegister::GRP1:      p1.pokeGRP(dataBus); p0.vshift(); bl.vshift(); break;
            case TIARegister::HMP0:      p0ec.setHM(dataBus); break;
            case TIARegister::HMP1:      p1ec.setHM(dataBus); break;
            case TIARegister::HMM0:      m0ec.setHM(dataBus); break;
            case TIARegister::HMM1:      m1ec.setHM(dataBus); break;
            case TIARegister::HMBL:      blec.setHM(dataBus); break;

            default:

                break;
        }
    }


    //
    // Logic analyzer
    //

    if (emulator.isTracking() && x < Texture::width) logicAnalyzer.recordSignals();


    //
    // Beam position
    //

    x++;
}

void
TIA::sofHandler()
{
    y = 0;
    vsedge = false;
}

void
TIA::eofHandler()
{
    // Evaluate the statistics of the finished frame
    wsyncHalt = frameCycles ? double(haltCycles) / double(frameCycles) : 0.0;
    frameCycles = haltCycles = 0;

    // Auto-detect the chip revision if requested
    if (config.autoDetect && config.revision != videoPort.predict()) {

        logmsg(LOG_TIA, "Switching to %s\n", TIARevisionEnum::key(videoPort.predict()));
        setOption(Opt::TIA_REVISION, i64(videoPort.predict()));
    }

    // Finish the X-Ray texture
    if (xray.isActive()) xray.endFrame(emuTexture, dmaTexture);

    // Switch texture buffers
    if (emuTexture == emuTexture1) {

        assert(dmaTexture == dmaTexture1);
        emuTexture = emuTexture2;
        dmaTexture = dmaTexture2;

    } else {

        assert(emuTexture == emuTexture2);
        assert(dmaTexture == dmaTexture2);
        emuTexture = emuTexture1;
        dmaTexture = dmaTexture1;
    }
}

}
