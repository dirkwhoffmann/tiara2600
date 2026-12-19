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
enum_long(OPT)
{
    // Host
    OPT_HOST_REFRESH_RATE,      ///< Video refresh rate of the host display
    OPT_HOST_SAMPLE_RATE,       ///< Audio sample rate of the host display
    OPT_HOST_FRAMEBUF_WIDTH,    ///< Current width of the emulator window
    OPT_HOST_FRAMEBUF_HEIGHT,   ///< Current height of the emulator window

    // Atari
    OPT_ATARI_WARP_MODE,        ///< Warp activation mode
    OPT_ATARI_VSYNC,            ///< Sync the frame rate with the VSYNC signal
    OPT_ATARI_SPEED_BOOST,      ///< Speed adjustment in percent
    OPT_ATARI_RUN_AHEAD,        ///< Number of run-ahead frames
    OPT_ATARI_FAST_PATHS,       ///< Enable emulation optimizations
    ///<
    // Snapshots
    OPT_ATARI_SNAP_COMPRESS,    ///< Compress snapshot data

    // TIA
    OPT_TIA_REVISION,           ///< Chip revision
    OPT_TIA_AUTO_DETECT,        ///< Derive the chip revision automatically
    OPT_TIA_COLLISIONS,         ///< Collision checking
    OPT_TIA_REG_LOCK,           ///< Register write-protection mask
    OPT_TIA_REG_WATCH,          ///< Register watch mask

    // PIA
    OPT_RAM_INIT_PATTERN,       ///< Initial RAM values

    // X-Ray
    OPT_XRAY_MODE,              ///< X-Ray mode (off, signals, layers, crosshairs)
    OPT_XRAY_OVERLAY,           ///< Merge the X-Ray texture into the picture
    OPT_XRAY_OVERLAY_STYLE,     ///< How the X-Ray texture is merged
    OPT_XRAY_OVERLAY_OPACITY,   ///< Opacity of the X-Ray texture
    OPT_XRAY_CUT_LAYERS,        ///< Layers to cut out (one bit per XRayLayer)
    OPT_XRAY_CHANNEL0,          ///< Show channel 0 (playfield writes)
    OPT_XRAY_CHANNEL1,          ///< Show channel 1 (player writes)
    OPT_XRAY_CHANNEL2,          ///< Show channel 2 (missile and ball writes)
    OPT_XRAY_CHANNEL3,          ///< Show channel 3 (color writes)
    OPT_XRAY_CHANNEL4,          ///< Show channel 4 (motion writes)
    OPT_XRAY_CHANNEL5,          ///< Show channel 5 (sound writes)
    OPT_XRAY_CHANNEL6,          ///< Show channel 6 (CPU wait cycles)
    OPT_XRAY_CHANNEL7,          ///< Show channel 7 (HMOVE activity)
    OPT_XRAY_CHANNEL8,          ///< Show channel 8 (blanking areas)
    OPT_XRAY_COLOR0,            ///< Color of channel 0 and layer 0 (playfield)
    OPT_XRAY_COLOR1,            ///< Color of channel 1 and layer 1 (ball)
    OPT_XRAY_COLOR2,            ///< Color of channel 2 and layer 2 (missile 0)
    OPT_XRAY_COLOR3,            ///< Color of channel 3 and layer 3 (missile 1)
    OPT_XRAY_COLOR4,            ///< Color of channel 4 and layer 4 (player 0)
    OPT_XRAY_COLOR5,            ///< Color of channel 5 and layer 5 (player 1)
    OPT_XRAY_COLOR6,            ///< Color of channel 6 and layer 6 (background)
    OPT_XRAY_COLOR7,            ///< Color of channel 7
    OPT_XRAY_COLOR8,            ///< Color of channel 8

    // Logic Analyzer
    OPT_LA_PROBE0,              ///< Probe on channel 0
    OPT_LA_PROBE1,              ///< Probe on channel 1
    OPT_LA_PROBE2,              ///< Probe on channel 2
    OPT_LA_PROBE3,              ///< Probe on channel 3

    // Cartridge port
    OPT_CART_TYPE,              ///< Type of the plugged-in cartridge

    // Video port
    OPT_VID_WHITE_NOISE,        ///< Generate white-noise when switched off

    // Monitor
    OPT_MON_PALETTE,            ///< Color palette
    OPT_MON_BRIGHTNESS,         ///< Brightness
    OPT_MON_CONTRAST,           ///< Contrast
    OPT_MON_SATURATION,         ///< Color saturation
    OPT_MON_HCENTER,            ///< Horizontal centering
    OPT_MON_VCENTER,            ///< Vertical centering
    OPT_MON_HZOOM,              ///< Horizontal zoom
    OPT_MON_VZOOM,              ///< Vertical centering
    OPT_MON_UPSCALER,           ///< Pixel upscaler
    OPT_MON_BLUR,               ///< Blur enable
    OPT_MON_BLUR_RADIUS,        ///< Blur radius
    OPT_MON_BLOOM,              ///< Bloom enable
    OPT_MON_BLOOM_RADIUS,       ///< Bloom radius
    OPT_MON_BLOOM_BRIGHTNESS,   ///< Bloom brightness
    OPT_MON_BLOOM_WEIGHT,       ///< Bloom weight
    OPT_MON_DOTMASK,            ///< Dotmask pattern
    OPT_MON_DOTMASK_BRIGHTNESS, ///< Dotmask brightness
    OPT_MON_SCANLINES,          ///< Scanline mode
    OPT_MON_SCANLINE_BRIGHTNESS,///< Scanline brightness
    OPT_MON_SCANLINE_WEIGHT,    ///< Scanline weight
    OPT_MON_DISALIGNMENT,       ///< Cathode ray disalignment enable
    OPT_MON_DISALIGNMENT_H,     ///< Horizontal cathode ray disalignment
    OPT_MON_DISALIGNMENT_V,     ///< Vertical cathode ray disalignment

    // Audio port
    OPT_AUD_SAMPLING,           ///< Audio sampling mode
    OPT_AUD_VOL0,               ///< Channel 0 volume
    OPT_AUD_VOL1,               ///< Channel 1 volume
    OPT_AUD_PAN0,               ///< Channel 0 panning
    OPT_AUD_PAN1,               ///< Channel 1 panning
    OPT_AUD_VOL_L,              ///< Master volume (left channel)
    OPT_AUD_VOL_R,              ///< Master volume (right channel)

    // Memory
    OPT_MEM_HEATMAP,            ///< Memory heatmap

    // Mouse
    OPT_MOUSE_SHAKE_DETECT,     ///< Detect a shaking mouse

    // Joystick
    OPT_AUTOFIRE,               ///< Autofire status [on/off]
    OPT_AUTOFIRE_BURSTS,        ///< Burst mode (on/off)
    OPT_AUTOFIRE_BULLETS,       ///< Number of bullets per burst
    OPT_AUTOFIRE_DELAY,         ///< Delay between two shots [frames]

    // Paddles
    OPT_PADDLE_ORIENTATION,     ///< Paddle value mapping scheme

    // Remote servers
    OPT_SRV_PORT,
    OPT_SRV_PROTOCOL,
    OPT_SRV_AUTORUN,
    OPT_SRV_VERBOSE,


    OPT_COUNT
};
typedef OPT Option;

struct OptionEnum : utl::Reflectable<OptionEnum, Option> {

    static constexpr long minVal = 0;
    static constexpr long maxVal = OPT_COUNT - 1;

    static const char *prefix() { return "OPT"; }
    static const char *_key(long value)
    {
        switch (value) {

            case OPT_HOST_REFRESH_RATE:     return "HOST.REFRESH_RATE";
            case OPT_HOST_SAMPLE_RATE:      return "HOST.SAMPLE_RATE";
            case OPT_HOST_FRAMEBUF_WIDTH:   return "HOST.FRAMEBUF_WIDTH";
            case OPT_HOST_FRAMEBUF_HEIGHT:  return "HOST.FRAMEBUF_HEIGHT";

            case OPT_ATARI_WARP_MODE:       return "ATARI.WARP_MODE";
            case OPT_ATARI_VSYNC:           return "ATARI.VSYNC";
            case OPT_ATARI_SPEED_BOOST:     return "ATARI.SPEED_BOOST";
            case OPT_ATARI_RUN_AHEAD:       return "ATARI.RUN_AHEAD";
            case OPT_ATARI_FAST_PATHS:      return "ATARI.FAST_PATHS";

            case OPT_ATARI_SNAP_COMPRESS:   return "C64.SNAP_COMPRESS";

            case OPT_TIA_REVISION:          return "TIA.REVISION";
            case OPT_TIA_AUTO_DETECT:       return "TIA.AUTO_DETECT";
            case OPT_TIA_COLLISIONS:        return "TIA.COLLISIONS";
            case OPT_TIA_REG_LOCK:          return "TIA.REG_LOCK";
            case OPT_TIA_REG_WATCH:         return "TIA.REG_WATCH";

            case OPT_RAM_INIT_PATTERN:      return "PIA.RAM_INIT_PATTERN";

            case OPT_XRAY_MODE:             return "XRAY.MODE";
            case OPT_XRAY_OVERLAY:          return "XRAY.OVERLAY";
            case OPT_XRAY_OVERLAY_STYLE:    return "XRAY.OVERLAY_STYLE";
            case OPT_XRAY_OVERLAY_OPACITY:  return "XRAY.OVERLAY_OPACITY";
            case OPT_XRAY_CUT_LAYERS:       return "XRAY.CUT_LAYERS";
            case OPT_XRAY_CHANNEL0:         return "XRAY.CHANNEL0";
            case OPT_XRAY_CHANNEL1:         return "XRAY.CHANNEL1";
            case OPT_XRAY_CHANNEL2:         return "XRAY.CHANNEL2";
            case OPT_XRAY_CHANNEL3:         return "XRAY.CHANNEL3";
            case OPT_XRAY_CHANNEL4:         return "XRAY.CHANNEL4";
            case OPT_XRAY_CHANNEL5:         return "XRAY.CHANNEL5";
            case OPT_XRAY_CHANNEL6:         return "XRAY.CHANNEL6";
            case OPT_XRAY_CHANNEL7:         return "XRAY.CHANNEL7";
            case OPT_XRAY_CHANNEL8:         return "XRAY.CHANNEL8";
            case OPT_XRAY_COLOR0:           return "XRAY.COLOR0";
            case OPT_XRAY_COLOR1:           return "XRAY.COLOR1";
            case OPT_XRAY_COLOR2:           return "XRAY.COLOR2";
            case OPT_XRAY_COLOR3:           return "XRAY.COLOR3";
            case OPT_XRAY_COLOR4:           return "XRAY.COLOR4";
            case OPT_XRAY_COLOR5:           return "XRAY.COLOR5";
            case OPT_XRAY_COLOR6:           return "XRAY.COLOR6";
            case OPT_XRAY_COLOR7:           return "XRAY.COLOR7";
            case OPT_XRAY_COLOR8:           return "XRAY.COLOR8";

            case OPT_LA_PROBE0:             return "LA.PROBE0";
            case OPT_LA_PROBE1:             return "LA.PROBE1";
            case OPT_LA_PROBE2:             return "LA.PROBE2";
            case OPT_LA_PROBE3:             return "LA.PROBE3";

            case OPT_CART_TYPE:             return "CART.TYPE";

            case OPT_VID_WHITE_NOISE:       return "VID.WHITE_NOISE";

            case OPT_MON_PALETTE:           return "MON.PALETTE";
            case OPT_MON_BRIGHTNESS:        return "MON.BRIGHTNESS";
            case OPT_MON_CONTRAST:          return "MON.CONTRAST";
            case OPT_MON_SATURATION:        return "MON.SATURATION";
            case OPT_MON_HCENTER:           return "MON.HCENTER";
            case OPT_MON_VCENTER:           return "MON.VCENTER";
            case OPT_MON_HZOOM:             return "MON.HZOOM";
            case OPT_MON_VZOOM:             return "MON.VZOOM";
            case OPT_MON_UPSCALER:          return "MON.UPSCALER";
            case OPT_MON_BLUR:              return "MON.BLUR";
            case OPT_MON_BLUR_RADIUS:       return "MON.BLUR_RADIUS";
            case OPT_MON_BLOOM:             return "MON.BLOOM";
            case OPT_MON_BLOOM_RADIUS:      return "MON.BLOOM_RADIUS";
            case OPT_MON_BLOOM_BRIGHTNESS:  return "MON.BLOOM_BRIGHTNESS";
            case OPT_MON_BLOOM_WEIGHT:      return "MON.BLOOM_WEIGHT";
            case OPT_MON_DOTMASK:           return "MON.DOTMASK";
            case OPT_MON_DOTMASK_BRIGHTNESS:    return "MON.DOTMASK_BRIGHTNESS";
            case OPT_MON_SCANLINES:             return "MON.SCANLINES";
            case OPT_MON_SCANLINE_BRIGHTNESS:   return "MON.SCANLINE_BRIGHTNESS";
            case OPT_MON_SCANLINE_WEIGHT:       return "MON.SCANLINE_WEIGHT";
            case OPT_MON_DISALIGNMENT:      return "MON.DISALIGNMENT";
            case OPT_MON_DISALIGNMENT_H:    return "MON.DISALIGNMENT_H";
            case OPT_MON_DISALIGNMENT_V:    return "MON.DISALIGNMENT_V";

            case OPT_AUD_SAMPLING:          return "AUD.SAMPLING";
            case OPT_AUD_VOL0:              return "AUD.VOL0";
            case OPT_AUD_VOL1:              return "AUD.VOL1";
            case OPT_AUD_PAN0:              return "AUD.PAN0";
            case OPT_AUD_PAN1:              return "AUD.PAN1";
            case OPT_AUD_VOL_L:             return "AUD.VOLL";
            case OPT_AUD_VOL_R:             return "AUD.VOLR";

            case OPT_MEM_HEATMAP:           return "MEM.HEATMAP";

            case OPT_MOUSE_SHAKE_DETECT:    return "MOUSE.SHAKE_DETECTION";

            case OPT_AUTOFIRE:              return "AUTOFIRE.ENABLE";
            case OPT_AUTOFIRE_BURSTS:       return "AUTOFIRE.BURSTS";
            case OPT_AUTOFIRE_BULLETS:      return "AUTOFIRE.BULLETS";
            case OPT_AUTOFIRE_DELAY:        return "AUTOFIRE.DELAY";

            case OPT_PADDLE_ORIENTATION:    return "PADDLE.ORIENTATION";

            case OPT_SRV_PORT:              return "SRV.PORT";
            case OPT_SRV_PROTOCOL:          return "SRV.PROTOCOL";
            case OPT_SRV_AUTORUN:           return "SRV.AUTORUN";
            case OPT_SRV_VERBOSE:           return "SRV.VERBOSE";


            case OPT_COUNT:                 return "???";
        }
        return "???";
    }

    static const char *help(Option value)
    {
        switch (value) {

            case OPT_HOST_REFRESH_RATE:     return "Host video refresh rate";
            case OPT_HOST_SAMPLE_RATE:      return "Host audio sample rate";
            case OPT_HOST_FRAMEBUF_WIDTH:   return "Window width";
            case OPT_HOST_FRAMEBUF_HEIGHT:  return "Window height";

            case OPT_ATARI_WARP_MODE:       return "Warp activation";
            case OPT_ATARI_VSYNC:           return "VSYNC mode";
            case OPT_ATARI_SPEED_BOOST:     return "Speed adjustment";
            case OPT_ATARI_RUN_AHEAD:       return "Run-ahead frames";
            case OPT_ATARI_FAST_PATHS:      return "Enable emulation optimizations";

            case OPT_ATARI_SNAP_COMPRESS:   return "Compress snapshot data";

            case OPT_TIA_REVISION:          return "Video standard";
            case OPT_TIA_AUTO_DETECT:       return "Derive the video standard automatically";
            case OPT_TIA_COLLISIONS:        return "Collision checking";
            case OPT_TIA_REG_LOCK:          return "Write-protection mask";
            case OPT_TIA_REG_WATCH:         return "Watch mask";

            case OPT_RAM_INIT_PATTERN:      return "Memory start-up pattern";

            case OPT_XRAY_MODE:             return "X-Ray mode";
            case OPT_XRAY_OVERLAY:          return "2D overlay";
            case OPT_XRAY_OVERLAY_STYLE:    return "Overlay style";
            case OPT_XRAY_OVERLAY_OPACITY:  return "Overlay opacity";
            case OPT_XRAY_CUT_LAYERS:       return "Cut layers";
            case OPT_XRAY_CHANNEL0:         return "Playfield writes";
            case OPT_XRAY_CHANNEL1:         return "Player writes";
            case OPT_XRAY_CHANNEL2:         return "Missile and ball writes";
            case OPT_XRAY_CHANNEL3:         return "Color writes";
            case OPT_XRAY_CHANNEL4:         return "Motion writes";
            case OPT_XRAY_CHANNEL5:         return "Sound writes";
            case OPT_XRAY_CHANNEL6:         return "CPU wait cycles";
            case OPT_XRAY_CHANNEL7:         return "HMOVE activity";
            case OPT_XRAY_CHANNEL8:         return "Blanking areas";
            case OPT_XRAY_COLOR0:           return "Color 0";
            case OPT_XRAY_COLOR1:           return "Color 1";
            case OPT_XRAY_COLOR2:           return "Color 2";
            case OPT_XRAY_COLOR3:           return "Color 3";
            case OPT_XRAY_COLOR4:           return "Color 4";
            case OPT_XRAY_COLOR5:           return "Color 5";
            case OPT_XRAY_COLOR6:           return "Color 6";
            case OPT_XRAY_COLOR7:           return "Color 7";
            case OPT_XRAY_COLOR8:           return "Color 8";

            case OPT_LA_PROBE0:             return "Channel 0 probe";
            case OPT_LA_PROBE1:             return "Channel 1 probe";
            case OPT_LA_PROBE2:             return "Channel 2 probe";
            case OPT_LA_PROBE3:             return "Channel 3 probe";

            case OPT_CART_TYPE:             return "Cartridge type";

            case OPT_VID_WHITE_NOISE:       return "White noise";

            case OPT_MON_PALETTE:           return "Color palette";
            case OPT_MON_BRIGHTNESS:        return "Monitor brightness";
            case OPT_MON_CONTRAST:          return "Monitor contrast";
            case OPT_MON_SATURATION:        return "Monitor saturation";
            case OPT_MON_HCENTER:           return "Horizontal center";
            case OPT_MON_VCENTER:           return "Vertical center";
            case OPT_MON_HZOOM:             return "Horizontal zoom";
            case OPT_MON_VZOOM:             return "Vertical zoom";
            case OPT_MON_UPSCALER:          return "Upscaler";
            case OPT_MON_BLUR:              return "Blur";
            case OPT_MON_BLUR_RADIUS:       return "Blur radius";
            case OPT_MON_BLOOM:             return "Bloom";
            case OPT_MON_BLOOM_RADIUS:      return "Bloom radius";
            case OPT_MON_BLOOM_BRIGHTNESS:  return "Bloom brightness";
            case OPT_MON_BLOOM_WEIGHT:      return "Bloom weight";
            case OPT_MON_DOTMASK:           return "Dotmask";
            case OPT_MON_DOTMASK_BRIGHTNESS:    return "Dotmask brightness";
            case OPT_MON_SCANLINES:             return "Scanlines";
            case OPT_MON_SCANLINE_BRIGHTNESS:   return "Scanline brightness";
            case OPT_MON_SCANLINE_WEIGHT:       return "Scanline weight";
            case OPT_MON_DISALIGNMENT:      return "Cathode rays disalignment";
            case OPT_MON_DISALIGNMENT_H:    return "Horizontal cathode ray shift";
            case OPT_MON_DISALIGNMENT_V:    return "Vertical cathode ray shift";

            case OPT_AUD_SAMPLING:          return "Audio sampling method";
            case OPT_AUD_VOL0:              return "Channel 0 volume";
            case OPT_AUD_VOL1:              return "Channel 1 volume";
            case OPT_AUD_PAN0:              return "Channel 0 pan";
            case OPT_AUD_PAN1:              return "Channel 1 pan";
            case OPT_AUD_VOL_L:             return "Master volume (left)";
            case OPT_AUD_VOL_R:             return "Master volume (right)";

            case OPT_MEM_HEATMAP:           return "Heatmap";

            case OPT_MOUSE_SHAKE_DETECT:    return "Detect a shaked mouse";

            case OPT_AUTOFIRE:              return "Autofire";
            case OPT_AUTOFIRE_BURSTS:       return "Burst mode";
            case OPT_AUTOFIRE_BULLETS:      return "Number of bullets per burst";
            case OPT_AUTOFIRE_DELAY:        return "Autofire delay in frames";

            case OPT_PADDLE_ORIENTATION:    return "Paddle value mapping scheme";

            case OPT_SRV_PORT:              return "Server port";
            case OPT_SRV_PROTOCOL:          return "Server protocol";
            case OPT_SRV_AUTORUN:           return "Auto run";
            case OPT_SRV_VERBOSE:           return "Verbose mode";


            case OPT_COUNT:                 return "???";
        }
        return "???";
    }
};

}
