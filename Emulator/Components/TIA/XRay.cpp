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
#include "XRay.h"
#include "Emulator.h"

namespace tiara {

//
// Recording
//

const RecordedSignals *
XRay::getSignals(isize line) const
{
    assert(line >= 0 && line < Texture::height);
    return stable.data() + line * Texture::width;
}

RecordedSignals
XRay::capture(isize objects, TIAColor color) const
{
    static_assert(sizeof(RecordedSignals) == 8);

    auto flag = [](bool value, XRaySignal signal) { return value ? signal : 0; };

    return RecordedSignals {

        .addrBus    = atari.addrBus,
        .dataBus    = atari.dataBus,
        .reg        = u8(reg),
        .objects    = u8(u8(color) << 6 | objects),
        .hmc        = u8(tia.hmc),
        .intim      = pia.spyReg(u16(PIARegister::INTIM)),
        .flags      = u8(flag(tia.hc.phi1(), XRAY_PHI1) |
                         flag(tia.hc.phi2(), XRAY_PHI2) |
                         flag(tia.rdy, XRAY_RDY) |
                         flag(tia.sec.get(), XRAY_SEC) |
                         flag(tia.secl, XRAY_SECL) |
                         flag(tia.vs, XRAY_VSYNC) |
                         flag(tia.vblank & 0x02, XRAY_VBLANK) |
                         flag(!tia.hb.get(), XRAY_HBLANK))
    };
}

void
XRay::record(const RecordedSignals &signals)
{
    working[tia.y * Texture::width + tia.x] = signals;
}

void
XRay::clear()
{
    std::fill(working.begin(), working.end(), RecordedSignals { });
    std::fill(stable.begin(), stable.end(), RecordedSignals { });
}

void
XRay::_didReset(bool hard)
{
    if (hard) clear();
}

void
XRay::_didLoad()
{
    // The recorded signals belong to another state
    clear();
}

void
XRay::_pause()
{
    // Show the position the emulator has stopped at
    if (config.mode == XRayMode::CROSSHAIRS) refresh();
}


//
// Visualizing
//

std::optional<XRayChannel>
XRay::channelOf(TIARegister reg)
{
    switch (reg) {

        case TIARegister::CTRLPF: case TIARegister::PF0: case TIARegister::PF1: case TIARegister::PF2:

            return XRayChannel::PLAYFIELD;

        case TIARegister::NUSIZ0: case TIARegister::NUSIZ1: case TIARegister::REFP0: case TIARegister::REFP1:
        case TIARegister::RESP0: case TIARegister::RESP1: case TIARegister::GRP0: case TIARegister::GRP1:
        case TIARegister::VDELP0: case TIARegister::VDELP1:

            return XRayChannel::PLAYERS;

        case TIARegister::RESM0: case TIARegister::RESM1: case TIARegister::RESBL: case TIARegister::ENAM0:
        case TIARegister::ENAM1: case TIARegister::ENABL: case TIARegister::VDELBL: case TIARegister::RESMP0:
        case TIARegister::RESMP1:

            return XRayChannel::MISSILES;

        case TIARegister::COLUP0: case TIARegister::COLUP1: case TIARegister::COLUPF: case TIARegister::COLUBK:

            return XRayChannel::COLORS;

        case TIARegister::HMP0: case TIARegister::HMP1: case TIARegister::HMM0: case TIARegister::HMM1:
        case TIARegister::HMBL: case TIARegister::HMOVE: case TIARegister::HMCLR:

            return XRayChannel::MOTION;

        case TIARegister::AUDC0: case TIARegister::AUDC1: case TIARegister::AUDF0: case TIARegister::AUDF1:
        case TIARegister::AUDV0: case TIARegister::AUDV1:

            return XRayChannel::SOUND;

        default:
            return { };
    }
}

XRayLayer
XRay::layerOf(const RecordedSignals &signals)
{
    auto has = [&](TIAObject obj) { return signals.objects & (1 << int(obj)); };

    /* The TIA only selects a color. If several objects share this color, it is
     * undefined which one is seen. In score mode, the playfield is drawn in the
     * colors of the players.
     */
    switch (signals.color()) {

        case TIAColor::P0:

            return has(TIAObject::P0) ? XRayLayer::PLAYER0 : has(TIAObject::M0) ? XRayLayer::MISSILE0 : XRayLayer::PLAYFIELD;

        case TIAColor::P1:

            return has(TIAObject::P1) ? XRayLayer::PLAYER1 : has(TIAObject::M1) ? XRayLayer::MISSILE1 : XRayLayer::PLAYFIELD;

        case TIAColor::PF:

            return has(TIAObject::PF) ? XRayLayer::PLAYFIELD : XRayLayer::BALL;

        default:
            return XRayLayer::BACKGROUND;
    }
}

void
XRay::endFrame(u32 *emuTexture, u32 *xrayTexture)
{
    // Start a new recording. Lines that are not drawn by the game stay empty
    std::swap(working, stable);
    std::fill(working.begin(), working.end(), RecordedSignals { });

    // A frame can end inside a line. This line becomes the first one
    auto line = stable.begin() + tia.y * Texture::width;
    std::copy(line, line + std::min(tia.x, isize(Texture::width)), working.begin());

    draw(xrayTexture);

    if (config.overlay && config.compositor == XRayCompositor::CPU) {
        computeOverlay(emuTexture, xrayTexture);
    }
}

void
XRay::refresh()
{
    // The stable texture is the one the GUI displays
    if (isActive()) draw(tia.getDmaTexture());
}

void
XRay::draw(u32 *xrayTexture) const
{
    switch (config.mode) {

        case XRayMode::SIGNALS:     drawSignals(xrayTexture); return;
        case XRayMode::LAYERS:      drawLayers(xrayTexture); return;
        case XRayMode::CROSSHAIRS:  drawCrosshairs(xrayTexture); return;

        default:
            std::fill_n(xrayTexture, Texture::texels, black);
    }
}

void
XRay::drawSignals(u32 *xrayTexture) const
{
    // Disabled channels are transparent
    std::optional<u32> color[XRAY_CHANNEL_COUNT];
    for (isize i = 0; i < XRAY_CHANNEL_COUNT; i++) {
        if (config.channel[i]) color[i] = GpuColor<TexelFormat::ABGR>(rgb(i)).rawValue;
    }

    auto wait = color[isize(XRayChannel::WAIT)];
    auto hmove = color[isize(XRayChannel::HMOVE)];
    auto blank = color[isize(XRayChannel::BLANK)];

    for (isize i = 0; i < Texture::texels; i++) {

        auto &signals = stable[i];
        auto channel = channelOf(TIARegister(signals.reg));

        xrayTexture[i] =
        channel && color[isize(*channel)] ? *color[isize(*channel)] :
        wait && !signals.is(XRAY_RDY) ? *wait :
        hmove && (signals.is(XRAY_SEC) || signals.hmc) ? *hmove :
        blank && signals.flags & (XRAY_VSYNC | XRAY_VBLANK | XRAY_HBLANK) ? *blank :
        black;
    }
}

void
XRay::drawLayers(u32 *xrayTexture) const
{
    // Layers that have been cut out are replaced by a checkerboard
    u32 color[2][XRAY_LAYER_COUNT];
    for (isize i = 0; i < XRAY_LAYER_COUNT; i++) {

        color[0][i] = GpuColor<TexelFormat::ABGR>(rgb(i).shade(0.3)).rawValue;
        color[1][i] = GpuColor<TexelFormat::ABGR>(rgb(i).shade(0.1)).rawValue;
    }

    for (isize y = 0, i = 0; y < Texture::height; y++) {
        for (isize x = 0; x < Texture::width; x++, i++) {

            auto &signals = stable[i];
            auto layer = isize(layerOf(signals));

            bool visible = !(signals.flags & (XRAY_VBLANK | XRAY_HBLANK));
            bool cut = visible && GET_BIT(config.cutLayers, layer);

            // A pixel of the TIA is almost twice as wide as high
            xrayTexture[i] = cut ? color[(x / 2 ^ y / 4) & 1][layer] : black;
        }
    }
}

void
XRay::drawCrosshairs(u32 *xrayTexture) const
{
    std::fill_n(xrayTexture, Texture::texels, black);

    auto x = std::min(tia.x, isize(Texture::width - 1));
    auto y = std::min(tia.y, isize(Texture::height - 1));
    auto color = GpuColor<TexelFormat::ABGR>(u8(0xFF), u8(0x40), u8(0x40)).rawValue;

    for (isize i = 0; i < Texture::width; i++) xrayTexture[y * Texture::width + i] = color;
    for (isize i = 0; i < Texture::height; i++) xrayTexture[i * Texture::width + x] = color;
}

void
XRay::computeOverlay(u32 *emuTexture, const u32 *xrayTexture) const
{
    /* A colored X-Ray texel is mixed with the picture. A black one dims the
     * picture. The weights are the same in all cores.
     */
    double opacity = config.opacity / 255.0;
    double bgWeight = 0.0;
    double fgWeight = 0.0;

    switch (config.displayMode) {

        case XRayDisplayMode::FG_LAYER:

            fgWeight = 1.0 - opacity;
            break;

        case XRayDisplayMode::BG_LAYER:

            bgWeight = 1.0 - opacity;
            break;

        case XRayDisplayMode::ODD_EVEN_LAYERS:

            bgWeight = opacity;
            fgWeight = 1.0 - opacity;
            break;

        default:
            fatalError;
    }

    for (isize i = 0; i < Texture::texels; i++) {

        if (xrayTexture[i] != black) {

            GpuColor<TexelFormat::ABGR> xrayColor(xrayTexture[i]);
            GpuColor<TexelFormat::ABGR> emuColor(emuTexture[i]);
            emuTexture[i] = xrayColor.mix(emuColor, fgWeight).rawValue;

        } else if (bgWeight != 0.0) {

            GpuColor<TexelFormat::ABGR> emuColor(emuTexture[i]);
            emuTexture[i] = emuColor.shade(bgWeight).rawValue;
        }
    }
}

RgbColor
XRay::rgb(isize nr) const
{
    return RgbColor(GpuColor<TexelFormat::ABGR>(config.color[nr]));
}

}
