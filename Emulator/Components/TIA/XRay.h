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

#pragma once

#include "XRayTypes.h"
#include "SubComponent.h"
#include "Colors.h"
#include "Constants.h"
#include <optional>
#include <vector>

namespace tiara {

/* X-Ray makes the inner workings of the TIA visible. It records the state of
 * the machine in each color clock cycle and derives a texture from it, which
 * can be merged into the picture or displayed on its own.
 *
 * The recording only observes the machine. It runs as long as X-Ray is active.
 */
class XRay final : public SubComponent {

    friend class TIA;

    Descriptions descriptions = {{

        .name           = "XRay",
        .description    = "X-Ray Visualizer",
        .shell          = "xray"
    }};

    Options options = {

        OPT_XRAY_MODE,
        OPT_XRAY_OVERLAY,
        OPT_XRAY_OVERLAY_STYLE,
        OPT_XRAY_OVERLAY_OPACITY,
        OPT_XRAY_CUT_LAYERS,
        OPT_XRAY_CHANNEL0,
        OPT_XRAY_CHANNEL1,
        OPT_XRAY_CHANNEL2,
        OPT_XRAY_CHANNEL3,
        OPT_XRAY_CHANNEL4,
        OPT_XRAY_CHANNEL5,
        OPT_XRAY_CHANNEL6,
        OPT_XRAY_CHANNEL7,
        OPT_XRAY_CHANNEL8,
        OPT_XRAY_COLOR0,
        OPT_XRAY_COLOR1,
        OPT_XRAY_COLOR2,
        OPT_XRAY_COLOR3,
        OPT_XRAY_COLOR4,
        OPT_XRAY_COLOR5,
        OPT_XRAY_COLOR6,
        OPT_XRAY_COLOR7,
        OPT_XRAY_COLOR8
    };

    // A texel of this color has no effect
    static constexpr u32 black = 0xFF000000;

    // Current configuration
    XRayConfig config = { };

    /* The recorded signals, with one entry per texel. The emulator writes into
     * the working buffer. The other buffer contains the previous frame. Both
     * are swapped at the end of each frame.
     */
    std::vector<RecordedSignals> working = std::vector<RecordedSignals>(Texture::texels);
    std::vector<RecordedSignals> stable = std::vector<RecordedSignals>(Texture::texels);

    // The TIA register the CPU writes to in the current cycle
    TIARegister reg = TIA_VOID;


    //
    // Methods
    //

public:

    XRay(Atari &ref) : SubComponent(ref) { }

    XRay& operator= (const XRay& other) {

        CLONE(config)

        return *this;
    }


    //
    // Methods from Serializable
    //

public:

    template <class T> void serialize(T& worker) {

        if (isResetter(worker)) return;

        worker

        << config.mode
        << config.overlay
        << config.displayMode
        << config.opacity
        << config.channel
        << config.cutLayers
        << config.color;

    } SERIALIZERS(serialize);


    //
    // Methods from CoreComponent
    //

public:

    const Descriptions &getDescriptions() const override { return descriptions; }

private:

    void _dump(Category category, std::ostream &os) const override;
    void _didReset(bool hard) override;
    void _didLoad() override;
    void _pause() override;


    //
    // Methods from Configurable
    //

public:

    const XRayConfig &getConfig() const { return config; }
    const Options &getOptions() const override { return options; }
    i64 getOption(Option opt) const override;
    void checkOption(Option opt, i64 value) override;
    void setOption(Option opt, i64 value) override;


    //
    // Recording
    //

public:

    // Indicates whether signals are recorded
    bool isActive() const { return config.mode != XRAY_MODE_NONE; }

    // Returns the signals of the previous frame (one entry per texel)
    const RecordedSignals *getSignals(isize line) const;

private:

    // Reads all signals in the current color clock cycle
    RecordedSignals capture(isize objects, TIAColor color) const;

    // Records the current color clock cycle
    void record(const RecordedSignals &signals);

    // Deletes everything that has been recorded
    void clear();


    //
    // Visualizing
    //

public:

    // Returns the channel of a register write (if any)
    static std::optional<XRayChannel> channelOf(TIARegister reg);

    // Returns the layer that has provided a pixel
    static XRayLayer layerOf(const RecordedSignals &signals);

private:

    // Finishes the current frame
    void endFrame(u32 *emuTexture, u32 *xrayTexture);

    // Redraws the latest X-Ray texture (e.g., after changing a color)
    void refresh();

    // Recomputes the X-Ray texture. A black texel has no effect
    void draw(u32 *xrayTexture) const;
    void drawSignals(u32 *xrayTexture) const;
    void drawLayers(u32 *xrayTexture) const;
    void drawCrosshairs(u32 *xrayTexture) const;

    // Merges the X-Ray texture into the emulator texture
    void computeOverlay(u32 *emuTexture, const u32 *xrayTexture) const;

    // Returns the color of a channel or layer
    RgbColor rgb(isize nr) const;
};

}
