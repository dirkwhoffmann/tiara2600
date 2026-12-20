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

#include "BasicTypes.h"

namespace tiara {

//
// Enumerations
//

/// Configuration option
enum class Opt : long
{
    // Host
    HOST_REFRESH_RATE,      ///< Video refresh rate of the host display
    HOST_SAMPLE_RATE,       ///< Audio sample rate of the host display
    HOST_TEX_FORMAT,        ///< Texture format
    HOST_FRAMEBUF_WIDTH,    ///< Current width of the emulator window
    HOST_FRAMEBUF_HEIGHT,   ///< Current height of the emulator window

    // Atari
    ATARI_WARP_MODE,        ///< Warp activation mode
    ATARI_VSYNC,            ///< Sync the frame rate with the VSYNC signal
    ATARI_SPEED_BOOST,      ///< Speed adjustment in percent
    ATARI_RUN_AHEAD,        ///< Number of run-ahead frames
    ATARI_FAST_PATHS,       ///< Enable emulation optimizations

    // TIA
    TIA_REVISION,           ///< Chip revision
    TIA_AUTO_DETECT,        ///< Derive the chip revision automatically
    TIA_COLLISIONS,         ///< Collision checking
    TIA_REG_LOCK,           ///< Register write-protection mask
    TIA_REG_WATCH,          ///< Register watch mask

    // PIA
    RAM_INIT_PATTERN,       ///< Initial RAM values

    // X-Ray
    XRAY_MODE,              ///< X-Ray mode (off, signals, layers, crosshairs)
    XRAY_OVERLAY,           ///< Merge the X-Ray texture into the picture
    XRAY_OVERLAY_STYLE,     ///< How the X-Ray texture is merged
    XRAY_OVERLAY_OPACITY,   ///< Opacity of the X-Ray texture
    XRAY_CUT_LAYERS,        ///< Layers to cut out (one bit per XRayLayer)
    XRAY_CHANNEL0,          ///< Show channel 0 (playfield writes)
    XRAY_CHANNEL1,          ///< Show channel 1 (player writes)
    XRAY_CHANNEL2,          ///< Show channel 2 (missile and ball writes)
    XRAY_CHANNEL3,          ///< Show channel 3 (color writes)
    XRAY_CHANNEL4,          ///< Show channel 4 (motion writes)
    XRAY_CHANNEL5,          ///< Show channel 5 (sound writes)
    XRAY_CHANNEL6,          ///< Show channel 6 (CPU wait cycles)
    XRAY_CHANNEL7,          ///< Show channel 7 (HMOVE activity)
    XRAY_CHANNEL8,          ///< Show channel 8 (blanking areas)
    XRAY_COLOR0,            ///< Color of channel 0 and layer 0 (playfield)
    XRAY_COLOR1,            ///< Color of channel 1 and layer 1 (ball)
    XRAY_COLOR2,            ///< Color of channel 2 and layer 2 (missile 0)
    XRAY_COLOR3,            ///< Color of channel 3 and layer 3 (missile 1)
    XRAY_COLOR4,            ///< Color of channel 4 and layer 4 (player 0)
    XRAY_COLOR5,            ///< Color of channel 5 and layer 5 (player 1)
    XRAY_COLOR6,            ///< Color of channel 6 and layer 6 (background)
    XRAY_COLOR7,            ///< Color of channel 7
    XRAY_COLOR8,            ///< Color of channel 8
    XRAY_COMPOSITOR,        ///< Who merges the X-Ray texture into the picture

    // Logic Analyzer
    LA_PROBE0,              ///< Probe on channel 0
    LA_PROBE1,              ///< Probe on channel 1
    LA_PROBE2,              ///< Probe on channel 2
    LA_PROBE3,              ///< Probe on channel 3

    // Cartridge port
    CART_TYPE,              ///< Type of the plugged-in cartridge

    // Video port
    VID_WHITE_NOISE,        ///< Generate white-noise when switched off

    // Monitor
    MON_PALETTE,            ///< Color palette
    MON_BRIGHTNESS,         ///< Brightness
    MON_CONTRAST,           ///< Contrast
    MON_SATURATION,         ///< Color saturation
    MON_HCENTER,            ///< Horizontal centering
    MON_VCENTER,            ///< Vertical centering
    MON_HZOOM,              ///< Horizontal zoom
    MON_VZOOM,              ///< Vertical centering
    MON_UPSCALER,           ///< Pixel upscaler
    MON_BLUR,               ///< Blur enable
    MON_BLUR_RADIUS,        ///< Blur radius
    MON_BLOOM,              ///< Bloom enable
    MON_BLOOM_RADIUS,       ///< Bloom radius
    MON_BLOOM_BRIGHTNESS,   ///< Bloom brightness
    MON_BLOOM_WEIGHT,       ///< Bloom weight
    MON_DOTMASK,            ///< Dotmask pattern
    MON_DOTMASK_BRIGHTNESS, ///< Dotmask brightness
    MON_SCANLINES,          ///< Scanline mode
    MON_SCANLINE_BRIGHTNESS,///< Scanline brightness
    MON_SCANLINE_WEIGHT,    ///< Scanline weight
    MON_DISALIGNMENT,       ///< Cathode ray disalignment enable
    MON_DISALIGNMENT_H,     ///< Horizontal cathode ray disalignment
    MON_DISALIGNMENT_V,     ///< Vertical cathode ray disalignment

    // Audio port
    AUD_SAMPLING,           ///< Audio sampling mode
    AUD_VOL0,               ///< Channel 0 volume
    AUD_VOL1,               ///< Channel 1 volume
    AUD_PAN0,               ///< Channel 0 panning
    AUD_PAN1,               ///< Channel 1 panning
    AUD_VOL_L,              ///< Master volume (left channel)
    AUD_VOL_R,              ///< Master volume (right channel)

    // Memory
    MEM_HEATMAP,            ///< Memory heatmap

    // Mouse
    MOUSE_SHAKE_DETECT,     ///< Detect a shaking mouse

    // Joystick
    AUTOFIRE,               ///< Autofire status [on/off]
    AUTOFIRE_BURSTS,        ///< Burst mode (on/off)
    AUTOFIRE_BULLETS,       ///< Number of bullets per burst
    AUTOFIRE_DELAY,         ///< Delay between two shots [frames]

    // Paddles
    PADDLE_ORIENTATION,     ///< Paddle value mapping scheme

    // Remote servers
    SRV_PORT,
    SRV_PROTOCOL,
    SRV_AUTORUN,
    SRV_VERBOSE,


    COUNT
};

struct OptEnum : utl::Reflectable<OptEnum, Opt> {

    static constexpr long minVal = 0;
    static constexpr long maxVal = long(Opt::COUNT) - 1;

    static const char *prefix() { return "OPT"; }
    static const char *_key(Opt value)
    {
        switch (value) {

            case Opt::HOST_REFRESH_RATE:     return "HOST.REFRESH_RATE";
            case Opt::HOST_SAMPLE_RATE:      return "HOST.SAMPLE_RATE";
            case Opt::HOST_TEX_FORMAT:       return "HOST.TEX_FORMAT";
            case Opt::HOST_FRAMEBUF_WIDTH:   return "HOST.FRAMEBUF_WIDTH";
            case Opt::HOST_FRAMEBUF_HEIGHT:  return "HOST.FRAMEBUF_HEIGHT";

            case Opt::ATARI_WARP_MODE:       return "ATARI.WARP_MODE";
            case Opt::ATARI_VSYNC:           return "ATARI.VSYNC";
            case Opt::ATARI_SPEED_BOOST:     return "ATARI.SPEED_BOOST";
            case Opt::ATARI_RUN_AHEAD:       return "ATARI.RUN_AHEAD";
            case Opt::ATARI_FAST_PATHS:      return "ATARI.FAST_PATHS";


            case Opt::TIA_REVISION:          return "TIA.REVISION";
            case Opt::TIA_AUTO_DETECT:       return "TIA.AUTO_DETECT";
            case Opt::TIA_COLLISIONS:        return "TIA.COLLISIONS";
            case Opt::TIA_REG_LOCK:          return "TIA.REG_LOCK";
            case Opt::TIA_REG_WATCH:         return "TIA.REG_WATCH";

            case Opt::RAM_INIT_PATTERN:      return "PIA.RAM_INIT_PATTERN";

            case Opt::XRAY_MODE:             return "XRAY.MODE";
            case Opt::XRAY_OVERLAY:          return "XRAY.OVERLAY";
            case Opt::XRAY_OVERLAY_STYLE:    return "XRAY.OVERLAY_STYLE";
            case Opt::XRAY_OVERLAY_OPACITY:  return "XRAY.OVERLAY_OPACITY";
            case Opt::XRAY_CUT_LAYERS:       return "XRAY.CUT_LAYERS";
            case Opt::XRAY_CHANNEL0:         return "XRAY.CHANNEL0";
            case Opt::XRAY_CHANNEL1:         return "XRAY.CHANNEL1";
            case Opt::XRAY_CHANNEL2:         return "XRAY.CHANNEL2";
            case Opt::XRAY_CHANNEL3:         return "XRAY.CHANNEL3";
            case Opt::XRAY_CHANNEL4:         return "XRAY.CHANNEL4";
            case Opt::XRAY_CHANNEL5:         return "XRAY.CHANNEL5";
            case Opt::XRAY_CHANNEL6:         return "XRAY.CHANNEL6";
            case Opt::XRAY_CHANNEL7:         return "XRAY.CHANNEL7";
            case Opt::XRAY_CHANNEL8:         return "XRAY.CHANNEL8";
            case Opt::XRAY_COLOR0:           return "XRAY.COLOR0";
            case Opt::XRAY_COLOR1:           return "XRAY.COLOR1";
            case Opt::XRAY_COLOR2:           return "XRAY.COLOR2";
            case Opt::XRAY_COLOR3:           return "XRAY.COLOR3";
            case Opt::XRAY_COLOR4:           return "XRAY.COLOR4";
            case Opt::XRAY_COLOR5:           return "XRAY.COLOR5";
            case Opt::XRAY_COLOR6:           return "XRAY.COLOR6";
            case Opt::XRAY_COLOR7:           return "XRAY.COLOR7";
            case Opt::XRAY_COLOR8:           return "XRAY.COLOR8";
            case Opt::XRAY_COMPOSITOR:       return "XRAY.COMPOSITOR";

            case Opt::LA_PROBE0:             return "LA.PROBE0";
            case Opt::LA_PROBE1:             return "LA.PROBE1";
            case Opt::LA_PROBE2:             return "LA.PROBE2";
            case Opt::LA_PROBE3:             return "LA.PROBE3";

            case Opt::CART_TYPE:             return "CART.TYPE";

            case Opt::VID_WHITE_NOISE:       return "VID.WHITE_NOISE";

            case Opt::MON_PALETTE:           return "MON.PALETTE";
            case Opt::MON_BRIGHTNESS:        return "MON.BRIGHTNESS";
            case Opt::MON_CONTRAST:          return "MON.CONTRAST";
            case Opt::MON_SATURATION:        return "MON.SATURATION";
            case Opt::MON_HCENTER:           return "MON.HCENTER";
            case Opt::MON_VCENTER:           return "MON.VCENTER";
            case Opt::MON_HZOOM:             return "MON.HZOOM";
            case Opt::MON_VZOOM:             return "MON.VZOOM";
            case Opt::MON_UPSCALER:          return "MON.UPSCALER";
            case Opt::MON_BLUR:              return "MON.BLUR";
            case Opt::MON_BLUR_RADIUS:       return "MON.BLUR_RADIUS";
            case Opt::MON_BLOOM:             return "MON.BLOOM";
            case Opt::MON_BLOOM_RADIUS:      return "MON.BLOOM_RADIUS";
            case Opt::MON_BLOOM_BRIGHTNESS:  return "MON.BLOOM_BRIGHTNESS";
            case Opt::MON_BLOOM_WEIGHT:      return "MON.BLOOM_WEIGHT";
            case Opt::MON_DOTMASK:           return "MON.DOTMASK";
            case Opt::MON_DOTMASK_BRIGHTNESS:    return "MON.DOTMASK_BRIGHTNESS";
            case Opt::MON_SCANLINES:             return "MON.SCANLINES";
            case Opt::MON_SCANLINE_BRIGHTNESS:   return "MON.SCANLINE_BRIGHTNESS";
            case Opt::MON_SCANLINE_WEIGHT:       return "MON.SCANLINE_WEIGHT";
            case Opt::MON_DISALIGNMENT:      return "MON.DISALIGNMENT";
            case Opt::MON_DISALIGNMENT_H:    return "MON.DISALIGNMENT_H";
            case Opt::MON_DISALIGNMENT_V:    return "MON.DISALIGNMENT_V";

            case Opt::AUD_SAMPLING:          return "AUD.SAMPLING";
            case Opt::AUD_VOL0:              return "AUD.VOL0";
            case Opt::AUD_VOL1:              return "AUD.VOL1";
            case Opt::AUD_PAN0:              return "AUD.PAN0";
            case Opt::AUD_PAN1:              return "AUD.PAN1";
            case Opt::AUD_VOL_L:             return "AUD.VOLL";
            case Opt::AUD_VOL_R:             return "AUD.VOLR";

            case Opt::MEM_HEATMAP:           return "MEM.HEATMAP";

            case Opt::MOUSE_SHAKE_DETECT:    return "MOUSE.SHAKE_DETECTION";

            case Opt::AUTOFIRE:              return "AUTOFIRE.ENABLE";
            case Opt::AUTOFIRE_BURSTS:       return "AUTOFIRE.BURSTS";
            case Opt::AUTOFIRE_BULLETS:      return "AUTOFIRE.BULLETS";
            case Opt::AUTOFIRE_DELAY:        return "AUTOFIRE.DELAY";

            case Opt::PADDLE_ORIENTATION:    return "PADDLE.ORIENTATION";

            case Opt::SRV_PORT:              return "SRV.PORT";
            case Opt::SRV_PROTOCOL:          return "SRV.PROTOCOL";
            case Opt::SRV_AUTORUN:           return "SRV.AUTORUN";
            case Opt::SRV_VERBOSE:           return "SRV.VERBOSE";


            case Opt::COUNT:                 return "???";
        }
        return "???";
    }

    static const char *help(Opt value)
    {
        switch (value) {

            case Opt::HOST_REFRESH_RATE:     return "Host video refresh rate";
            case Opt::HOST_SAMPLE_RATE:      return "Host audio sample rate";
            case Opt::HOST_TEX_FORMAT:       return "Texture format";
            case Opt::HOST_FRAMEBUF_WIDTH:   return "Window width";
            case Opt::HOST_FRAMEBUF_HEIGHT:  return "Window height";

            case Opt::ATARI_WARP_MODE:       return "Warp activation";
            case Opt::ATARI_VSYNC:           return "VSYNC mode";
            case Opt::ATARI_SPEED_BOOST:     return "Speed adjustment";
            case Opt::ATARI_RUN_AHEAD:       return "Run-ahead frames";
            case Opt::ATARI_FAST_PATHS:      return "Enable emulation optimizations";


            case Opt::TIA_REVISION:          return "Video standard";
            case Opt::TIA_AUTO_DETECT:       return "Derive the video standard automatically";
            case Opt::TIA_COLLISIONS:        return "Collision checking";
            case Opt::TIA_REG_LOCK:          return "Write-protection mask";
            case Opt::TIA_REG_WATCH:         return "Watch mask";

            case Opt::RAM_INIT_PATTERN:      return "Memory start-up pattern";

            case Opt::XRAY_MODE:             return "X-Ray mode";
            case Opt::XRAY_OVERLAY:          return "2D overlay";
            case Opt::XRAY_OVERLAY_STYLE:    return "Overlay style";
            case Opt::XRAY_OVERLAY_OPACITY:  return "Overlay opacity";
            case Opt::XRAY_CUT_LAYERS:       return "Cut layers";
            case Opt::XRAY_CHANNEL0:         return "Playfield writes";
            case Opt::XRAY_CHANNEL1:         return "Player writes";
            case Opt::XRAY_CHANNEL2:         return "Missile and ball writes";
            case Opt::XRAY_CHANNEL3:         return "Color writes";
            case Opt::XRAY_CHANNEL4:         return "Motion writes";
            case Opt::XRAY_CHANNEL5:         return "Sound writes";
            case Opt::XRAY_CHANNEL6:         return "CPU wait cycles";
            case Opt::XRAY_CHANNEL7:         return "HMOVE activity";
            case Opt::XRAY_CHANNEL8:         return "Blanking areas";
            case Opt::XRAY_COLOR0:           return "Color 0";
            case Opt::XRAY_COLOR1:           return "Color 1";
            case Opt::XRAY_COLOR2:           return "Color 2";
            case Opt::XRAY_COLOR3:           return "Color 3";
            case Opt::XRAY_COLOR4:           return "Color 4";
            case Opt::XRAY_COLOR5:           return "Color 5";
            case Opt::XRAY_COLOR6:           return "Color 6";
            case Opt::XRAY_COLOR7:           return "Color 7";
            case Opt::XRAY_COLOR8:           return "Color 8";
            case Opt::XRAY_COMPOSITOR:       return "X-Ray compositor";

            case Opt::LA_PROBE0:             return "Channel 0 probe";
            case Opt::LA_PROBE1:             return "Channel 1 probe";
            case Opt::LA_PROBE2:             return "Channel 2 probe";
            case Opt::LA_PROBE3:             return "Channel 3 probe";

            case Opt::CART_TYPE:             return "Cartridge type";

            case Opt::VID_WHITE_NOISE:       return "White noise";

            case Opt::MON_PALETTE:           return "Color palette";
            case Opt::MON_BRIGHTNESS:        return "Monitor brightness";
            case Opt::MON_CONTRAST:          return "Monitor contrast";
            case Opt::MON_SATURATION:        return "Monitor saturation";
            case Opt::MON_HCENTER:           return "Horizontal center";
            case Opt::MON_VCENTER:           return "Vertical center";
            case Opt::MON_HZOOM:             return "Horizontal zoom";
            case Opt::MON_VZOOM:             return "Vertical zoom";
            case Opt::MON_UPSCALER:          return "Upscaler";
            case Opt::MON_BLUR:              return "Blur";
            case Opt::MON_BLUR_RADIUS:       return "Blur radius";
            case Opt::MON_BLOOM:             return "Bloom";
            case Opt::MON_BLOOM_RADIUS:      return "Bloom radius";
            case Opt::MON_BLOOM_BRIGHTNESS:  return "Bloom brightness";
            case Opt::MON_BLOOM_WEIGHT:      return "Bloom weight";
            case Opt::MON_DOTMASK:           return "Dotmask";
            case Opt::MON_DOTMASK_BRIGHTNESS:    return "Dotmask brightness";
            case Opt::MON_SCANLINES:             return "Scanlines";
            case Opt::MON_SCANLINE_BRIGHTNESS:   return "Scanline brightness";
            case Opt::MON_SCANLINE_WEIGHT:       return "Scanline weight";
            case Opt::MON_DISALIGNMENT:      return "Cathode rays disalignment";
            case Opt::MON_DISALIGNMENT_H:    return "Horizontal cathode ray shift";
            case Opt::MON_DISALIGNMENT_V:    return "Vertical cathode ray shift";

            case Opt::AUD_SAMPLING:          return "Audio sampling method";
            case Opt::AUD_VOL0:              return "Channel 0 volume";
            case Opt::AUD_VOL1:              return "Channel 1 volume";
            case Opt::AUD_PAN0:              return "Channel 0 pan";
            case Opt::AUD_PAN1:              return "Channel 1 pan";
            case Opt::AUD_VOL_L:             return "Master volume (left)";
            case Opt::AUD_VOL_R:             return "Master volume (right)";

            case Opt::MEM_HEATMAP:           return "Heatmap";

            case Opt::MOUSE_SHAKE_DETECT:    return "Detect a shaked mouse";

            case Opt::AUTOFIRE:              return "Autofire";
            case Opt::AUTOFIRE_BURSTS:       return "Burst mode";
            case Opt::AUTOFIRE_BULLETS:      return "Number of bullets per burst";
            case Opt::AUTOFIRE_DELAY:        return "Autofire delay in frames";

            case Opt::PADDLE_ORIENTATION:    return "Paddle value mapping scheme";

            case Opt::SRV_PORT:              return "Server port";
            case Opt::SRV_PROTOCOL:          return "Server protocol";
            case Opt::SRV_AUTORUN:           return "Auto run";
            case Opt::SRV_VERBOSE:           return "Verbose mode";


            case Opt::COUNT:                 return "???";
        }
        return "???";
    }
};

}
