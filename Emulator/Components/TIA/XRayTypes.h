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

#include "TIATypes.h"

namespace tiara {

//
// Enumerations
//

/// X-Ray mode
enum_long(XRAY_MODE)
{
    XRAY_MODE_NONE,             ///< X-Ray is switched off
    XRAY_MODE_SIGNALS,          ///< Visualizes register writes and the state of the TIA
    XRAY_MODE_LAYERS,           ///< Cuts out graphics objects
    XRAY_MODE_CROSSHAIRS        ///< Marks the beam position
};
typedef XRAY_MODE XRayMode;

struct XRayModeEnum : utl::Reflectable<XRayModeEnum, XRayMode> {

    static constexpr long minVal = 0;
    static constexpr long maxVal = XRAY_MODE_CROSSHAIRS;

    static const char *prefix() { return "XRAY_MODE"; }
    static const char *_key(long value)
    {
        switch (value) {

            case XRAY_MODE_NONE:        return "NONE";
            case XRAY_MODE_SIGNALS:     return "SIGNALS";
            case XRAY_MODE_LAYERS:      return "LAYERS";
            case XRAY_MODE_CROSSHAIRS:  return "CROSSHAIRS";
        }
        return "???";
    }
};

/// How the X-Ray texture is merged into the emulator texture
enum_long(XRAY_DISPLAY_MODE)
{
    XRAY_DISPLAY_MODE_FG_LAYER,         ///< Modulate the foreground layer
    XRAY_DISPLAY_MODE_BG_LAYER,         ///< Modulate the background layer
    XRAY_DISPLAY_MODE_ODD_EVEN_LAYERS   ///< Modulate both layers
};
typedef XRAY_DISPLAY_MODE XRayDisplayMode;

struct XRayDisplayModeEnum : utl::Reflectable<XRayDisplayModeEnum, XRayDisplayMode> {

    static constexpr long minVal = 0;
    static constexpr long maxVal = XRAY_DISPLAY_MODE_ODD_EVEN_LAYERS;

    static const char *prefix() { return "XRAY_DISPLAY_MODE"; }
    static const char *_key(long value)
    {
        switch (value) {

            case XRAY_DISPLAY_MODE_FG_LAYER:         return "FG_LAYER";
            case XRAY_DISPLAY_MODE_BG_LAYER:         return "BG_LAYER";
            case XRAY_DISPLAY_MODE_ODD_EVEN_LAYERS:  return "ODD_EVEN_LAYERS";
        }
        return "???";
    }
};

/* Channels of XRAY_MODE_SIGNALS. If several channels apply to a pixel, the one
 * with the lowest number is drawn.
 *
 * Writes to VSYNC, VBLANK, WSYNC, RSYNC, and CXCLR do not belong to a channel.
 * The effects of the first three are shown by WAIT and BLANK.
 */
/// Signals visualized by X-Ray
enum_long(XRAY_CHANNEL)
{
    XRAY_CHANNEL_PLAYFIELD,     ///< Register writes (playfield)
    XRAY_CHANNEL_PLAYERS,       ///< Register writes (players)
    XRAY_CHANNEL_MISSILES,      ///< Register writes (missiles and ball)
    XRAY_CHANNEL_COLORS,        ///< Register writes (colors)
    XRAY_CHANNEL_MOTION,        ///< Register writes (horizontal motion)
    XRAY_CHANNEL_SOUND,         ///< Register writes (sound)
    XRAY_CHANNEL_WAIT,          ///< The CPU waits for the next line
    XRAY_CHANNEL_HMOVE,         ///< The TIA carries out a HMOVE
    XRAY_CHANNEL_BLANK          ///< The beam is switched off
};
typedef XRAY_CHANNEL XRayChannel;

struct XRayChannelEnum : utl::Reflectable<XRayChannelEnum, XRayChannel> {

    static constexpr long minVal = 0;
    static constexpr long maxVal = XRAY_CHANNEL_BLANK;

    static const char *prefix() { return "XRAY_CHANNEL"; }
    static const char *_key(long value)
    {
        switch (value) {

            case XRAY_CHANNEL_PLAYFIELD:    return "PLAYFIELD";
            case XRAY_CHANNEL_PLAYERS:      return "PLAYERS";
            case XRAY_CHANNEL_MISSILES:     return "MISSILES";
            case XRAY_CHANNEL_COLORS:       return "COLORS";
            case XRAY_CHANNEL_MOTION:       return "MOTION";
            case XRAY_CHANNEL_SOUND:        return "SOUND";
            case XRAY_CHANNEL_WAIT:         return "WAIT";
            case XRAY_CHANNEL_HMOVE:        return "HMOVE";
            case XRAY_CHANNEL_BLANK:        return "BLANK";
        }
        return "???";
    }
};

/// Layers that can be cut out in XRAY_MODE_LAYERS (same order as TIAObject)
enum_long(XRAY_LAYER)
{
    XRAY_LAYER_PLAYFIELD,       ///< Playfield
    XRAY_LAYER_BALL,            ///< Ball
    XRAY_LAYER_MISSILE0,        ///< First missile
    XRAY_LAYER_MISSILE1,        ///< Second missile
    XRAY_LAYER_PLAYER0,         ///< First player
    XRAY_LAYER_PLAYER1,         ///< Second player
    XRAY_LAYER_BACKGROUND       ///< Background
};
typedef XRAY_LAYER XRayLayer;

struct XRayLayerEnum : utl::Reflectable<XRayLayerEnum, XRayLayer> {

    static constexpr long minVal = 0;
    static constexpr long maxVal = XRAY_LAYER_BACKGROUND;

    static const char *prefix() { return "XRAY_LAYER"; }
    static const char *_key(long value)
    {
        switch (value) {

            case XRAY_LAYER_PLAYFIELD:  return "PLAYFIELD";
            case XRAY_LAYER_BALL:       return "BALL";
            case XRAY_LAYER_MISSILE0:   return "MISSILE0";
            case XRAY_LAYER_MISSILE1:   return "MISSILE1";
            case XRAY_LAYER_PLAYER0:    return "PLAYER0";
            case XRAY_LAYER_PLAYER1:    return "PLAYER1";
            case XRAY_LAYER_BACKGROUND: return "BACKGROUND";
        }
        return "???";
    }
};

constexpr isize XRAY_CHANNEL_COUNT = XRAY_CHANNEL_BLANK + 1;
constexpr isize XRAY_LAYER_COUNT = XRAY_LAYER_BACKGROUND + 1;

/// Number of colors. The channels and the layers share the same palette
constexpr isize XRAY_COLOR_COUNT = XRAY_CHANNEL_COUNT;

/// Bits in RecordedSignals::flags (a set bit means that the signal is active)
enum XRaySignal : u8
{
    XRAY_PHI1   = 1 << 0,   ///< Phase 1 of the horizontal counter
    XRAY_PHI2   = 1 << 1,   ///< Phase 2 of the horizontal counter
    XRAY_RDY    = 1 << 2,   ///< The CPU is running
    XRAY_SEC    = 1 << 3,   ///< Start signal of a HMOVE
    XRAY_SECL   = 1 << 4,   ///< Latched start signal (extends the blank area)
    XRAY_VSYNC  = 1 << 5,   ///< Vertical sync
    XRAY_VBLANK = 1 << 6,   ///< Vertical blank
    XRAY_HBLANK = 1 << 7    ///< Horizontal blank
};


//
// Structures
//

/// State of the machine in a single color clock cycle
struct RecordedSignals
{
    u16 addrBus = 0;                        ///< Address bus
    u8 dataBus = 0;                         ///< Data bus
    u8 reg = TIA_VOID;                      ///< The TIA register the CPU writes to
    u8 objects = TIA_COLOR_BK << 6;         ///< Bits 0 - 5: active objects (TIAObject), 6 - 7: drawn color (TIAColor)
    u8 hmc = 0;                             ///< Horizontal motion counter
    u8 intim = 0;                           ///< Interval timer
    u8 flags = XRAY_RDY;                    ///< Signals (XRaySignal)

    bool is(XRaySignal signal) const { return flags & signal; }
    TIAColor color() const { return TIAColor(objects >> 6); }
};

/// Configuration of the X-Ray visualizer
typedef struct
{
    XRayMode mode;                          ///< X-Ray mode
    bool overlay;                           ///< Merge the X-Ray texture into the picture
    XRayDisplayMode displayMode;            ///< How the textures are merged
    u8 opacity;                             ///< Opacity of the overlay
    bool channel[XRAY_CHANNEL_COUNT];       ///< Enabled channels in XRAY_MODE_SIGNALS
    u8 cutLayers;                           ///< Layers cut out in XRAY_MODE_LAYERS (one bit per XRayLayer)
    u32 color[XRAY_COLOR_COUNT];            ///< Colors of the channels and layers (ABGR)
}
XRayConfig;

}
