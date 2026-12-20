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
#include "Defaults.h"
#include "Atari.h"

namespace tiara {

void
Defaults::registerFallbacks()
{
    registerFallback(Opt::HOST_REFRESH_RATE,          60);
    registerFallback(Opt::HOST_SAMPLE_RATE,           44100);
    registerFallback(Opt::HOST_TEX_FORMAT,            (i64)TexFormat::ABGR);
    registerFallback(Opt::HOST_FRAMEBUF_WIDTH,        0);
    registerFallback(Opt::HOST_FRAMEBUF_HEIGHT,       0);

    registerFallback(Opt::ATARI_WARP_MODE,            (i64)Warp::NEVER);
    registerFallback(Opt::ATARI_VSYNC,                false);
    registerFallback(Opt::ATARI_SPEED_BOOST,          100);
    registerFallback(Opt::ATARI_RUN_AHEAD,            0);
    registerFallback(Opt::ATARI_FAST_PATHS,           1);


    registerFallback(Opt::TIA_REVISION,               (i64)TIARevision::NTSC);
    registerFallback(Opt::TIA_AUTO_DETECT,            true);
    registerFallback(Opt::TIA_COLLISIONS,             0xFFFF);
    registerFallback(Opt::TIA_REG_LOCK,               0);
    registerFallback(Opt::TIA_REG_WATCH,              0);

    registerFallback(Opt::RAM_INIT_PATTERN,           (i64)RamPattern::ZEROES);

    registerFallback(Opt::XRAY_MODE,                  (i64)XRayMode::NONE);
    registerFallback(Opt::XRAY_OVERLAY,               false);
    registerFallback(Opt::XRAY_OVERLAY_STYLE,         (i64)XRayDisplayMode::FG_LAYER);
    registerFallback(Opt::XRAY_OVERLAY_OPACITY,       0x80);
    registerFallback(Opt::XRAY_CUT_LAYERS,            0);
    registerFallback(Opt::XRAY_CHANNEL0,              true);
    registerFallback(Opt::XRAY_CHANNEL1,              true);
    registerFallback(Opt::XRAY_CHANNEL2,              true);
    registerFallback(Opt::XRAY_CHANNEL3,              true);
    registerFallback(Opt::XRAY_CHANNEL4,              true);
    registerFallback(Opt::XRAY_CHANNEL5,              true);
    registerFallback(Opt::XRAY_CHANNEL6,              true);
    registerFallback(Opt::XRAY_CHANNEL7,              true);
    registerFallback(Opt::XRAY_CHANNEL8,              true);
    registerFallback(Opt::XRAY_COLOR0,                GpuColor<TexelFormat::ABGR>(0x40, 0x80, 0xFF).rawValue);
    registerFallback(Opt::XRAY_COLOR1,                GpuColor<TexelFormat::ABGR>(0xFF, 0x40, 0x40).rawValue);
    registerFallback(Opt::XRAY_COLOR2,                GpuColor<TexelFormat::ABGR>(0xFF, 0xC0, 0x00).rawValue);
    registerFallback(Opt::XRAY_COLOR3,                GpuColor<TexelFormat::ABGR>(0xFF, 0xFF, 0x00).rawValue);
    registerFallback(Opt::XRAY_COLOR4,                GpuColor<TexelFormat::ABGR>(0x00, 0xFF, 0x00).rawValue);
    registerFallback(Opt::XRAY_COLOR5,                GpuColor<TexelFormat::ABGR>(0xFF, 0x00, 0xFF).rawValue);
    registerFallback(Opt::XRAY_COLOR6,                GpuColor<TexelFormat::ABGR>(0x00, 0xC0, 0xC0).rawValue);
    registerFallback(Opt::XRAY_COLOR7,                GpuColor<TexelFormat::ABGR>(0xFF, 0x80, 0x00).rawValue);
    registerFallback(Opt::XRAY_COMPOSITOR,            (i64)XRayCompositor::CPU);
    registerFallback(Opt::XRAY_COLOR8,                GpuColor<TexelFormat::ABGR>(0x60, 0x60, 0x60).rawValue);

    registerFallback(Opt::LA_PROBE0,                  (i64)Probe::ADDR_BUS);
    registerFallback(Opt::LA_PROBE1,                  (i64)Probe::DATA_BUS);
    registerFallback(Opt::LA_PROBE2,                  (i64)Probe::NONE);
    registerFallback(Opt::LA_PROBE3,                  (i64)Probe::NONE);

    registerFallback(Opt::CART_TYPE,                  (i64)CartType::NONE);

    registerFallback(Opt::VID_WHITE_NOISE,            true);

    registerFallback(Opt::MON_PALETTE,                (i64)Palette::COLOR);
    registerFallback(Opt::MON_BRIGHTNESS,             50);
    registerFallback(Opt::MON_CONTRAST,               100);
    registerFallback(Opt::MON_SATURATION,             50);
    registerFallback(Opt::MON_HCENTER,                0);
    registerFallback(Opt::MON_VCENTER,                0);
    registerFallback(Opt::MON_HZOOM,                  55);
    registerFallback(Opt::MON_VZOOM,                  46);
    registerFallback(Opt::MON_UPSCALER,               (i64)Upscaler::NONE);
    registerFallback(Opt::MON_BLUR,                   true);
    registerFallback(Opt::MON_BLUR_RADIUS,            0);
    registerFallback(Opt::MON_BLOOM,                  false);
    registerFallback(Opt::MON_BLOOM_RADIUS,           1000);
    registerFallback(Opt::MON_BLOOM_BRIGHTNESS,       400);
    registerFallback(Opt::MON_BLOOM_WEIGHT,           1210);
    registerFallback(Opt::MON_DOTMASK,                (i64)Dotmask::NONE);
    registerFallback(Opt::MON_DOTMASK_BRIGHTNESS,     700);
    registerFallback(Opt::MON_SCANLINES,              (i64)Scanlines::NONE);
    registerFallback(Opt::MON_SCANLINE_BRIGHTNESS,    550);
    registerFallback(Opt::MON_SCANLINE_WEIGHT,        110);
    registerFallback(Opt::MON_DISALIGNMENT,           0);
    registerFallback(Opt::MON_DISALIGNMENT_H,         1000);
    registerFallback(Opt::MON_DISALIGNMENT_V,         1000);

    registerFallback(Opt::AUD_SAMPLING,               (i64)SamplingMethod::AVERAGE);
    registerFallback(Opt::AUD_VOL0,                   100);
    registerFallback(Opt::AUD_VOL1,                   100);
    registerFallback(Opt::AUD_PAN0,                   0);
    registerFallback(Opt::AUD_PAN1,                   0);
    registerFallback(Opt::AUD_VOL_L,                  50);
    registerFallback(Opt::AUD_VOL_R,                  50);

    registerFallback(Opt::MEM_HEATMAP,                false);
    
    registerFallback(Opt::MOUSE_SHAKE_DETECT,         true);

    registerFallback(Opt::AUTOFIRE,                   false);
    registerFallback(Opt::AUTOFIRE_BURSTS,            false);
    registerFallback(Opt::AUTOFIRE_BULLETS,           3);
    registerFallback(Opt::AUTOFIRE_DELAY,             5);

    registerFallback(Opt::PADDLE_ORIENTATION,         (i64)PaddleOrientation::HORIZONTAL);

    registerFallback(Opt::SRV_PORT,                   8081,                   { isize(ServerType::RSH) });
    registerFallback(Opt::SRV_PROTOCOL,               (i64)ServerProtocol::DEFAULT,   { isize(ServerType::RSH) });
    registerFallback(Opt::SRV_AUTORUN,                false,                  { isize(ServerType::RSH) });
    registerFallback(Opt::SRV_VERBOSE,                true,                   { isize(ServerType::RSH) });

}

}
