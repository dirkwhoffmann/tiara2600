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
#include "XRay.h"
#include "TIA.h"

namespace tiara {

void
XRay::_dump(Category category, std::ostream &os) const
{
    if (category == Category::Config) {

        dumpConfig(os);
    }
}

i64
XRay::getOption(Option opt) const
{
    switch (opt) {

        case OPT_XRAY_MODE:            return (i64)config.mode;
        case OPT_XRAY_OVERLAY:         return (i64)config.overlay;
        case OPT_XRAY_OVERLAY_STYLE:   return (i64)config.displayMode;
        case OPT_XRAY_OVERLAY_OPACITY: return (i64)config.opacity;
        case OPT_XRAY_CUT_LAYERS:      return (i64)config.cutLayers;

        case OPT_XRAY_CHANNEL0:
        case OPT_XRAY_CHANNEL1:
        case OPT_XRAY_CHANNEL2:
        case OPT_XRAY_CHANNEL3:
        case OPT_XRAY_CHANNEL4:
        case OPT_XRAY_CHANNEL5:
        case OPT_XRAY_CHANNEL6:
        case OPT_XRAY_CHANNEL7:
        case OPT_XRAY_CHANNEL8:

            return (i64)config.channel[opt - OPT_XRAY_CHANNEL0];

        case OPT_XRAY_COLOR0:
        case OPT_XRAY_COLOR1:
        case OPT_XRAY_COLOR2:
        case OPT_XRAY_COLOR3:
        case OPT_XRAY_COLOR4:
        case OPT_XRAY_COLOR5:
        case OPT_XRAY_COLOR6:
        case OPT_XRAY_COLOR7:
        case OPT_XRAY_COLOR8:

            return (i64)config.color[opt - OPT_XRAY_COLOR0];

        default:
            fatalError;
    }
}

void
XRay::checkOption(Option opt, i64 value)
{
    switch (opt) {

        case OPT_XRAY_MODE:

            if (!XRayModeEnum::isValid(value)) {
                throw Error(TIARA_ERROR_OPT_INV_ARG, XRayModeEnum::keyList());
            }
            return;

        case OPT_XRAY_OVERLAY_STYLE:

            if (!XRayDisplayModeEnum::isValid(value)) {
                throw Error(TIARA_ERROR_OPT_INV_ARG, XRayDisplayModeEnum::keyList());
            }
            return;

        case OPT_XRAY_OVERLAY_OPACITY:

            if (value < 0 || value > 255) {
                throw Error(TIARA_ERROR_OPT_INV_ARG, "0...255");
            }
            return;

        case OPT_XRAY_CUT_LAYERS:

            if (value < 0 || value >= 1 << XRAY_LAYER_COUNT) {
                throw Error(TIARA_ERROR_OPT_INV_ARG, "0x00...0x7F");
            }
            return;

        case OPT_XRAY_OVERLAY:
        case OPT_XRAY_CHANNEL0:
        case OPT_XRAY_CHANNEL1:
        case OPT_XRAY_CHANNEL2:
        case OPT_XRAY_CHANNEL3:
        case OPT_XRAY_CHANNEL4:
        case OPT_XRAY_CHANNEL5:
        case OPT_XRAY_CHANNEL6:
        case OPT_XRAY_CHANNEL7:
        case OPT_XRAY_CHANNEL8:
        case OPT_XRAY_COLOR0:
        case OPT_XRAY_COLOR1:
        case OPT_XRAY_COLOR2:
        case OPT_XRAY_COLOR3:
        case OPT_XRAY_COLOR4:
        case OPT_XRAY_COLOR5:
        case OPT_XRAY_COLOR6:
        case OPT_XRAY_COLOR7:
        case OPT_XRAY_COLOR8:

            return;

        default:
            throw Error(TIARA_ERROR_OPT_UNSUPPORTED);
    }
}

void
XRay::setOption(Option opt, i64 value)
{
    checkOption(opt, value);

    switch (opt) {

        case OPT_XRAY_MODE:
        {
            auto wasActive = isActive();
            config.mode = (XRayMode)value;

            // Don't show an old recording when X-Ray is turned on again
            if (wasActive && !isActive()) { clear(); tia.resetDmaTextures(); }
            break;
        }
        case OPT_XRAY_OVERLAY:         config.overlay = bool(value); return;
        case OPT_XRAY_OVERLAY_STYLE:   config.displayMode = (XRayDisplayMode)value; return;
        case OPT_XRAY_OVERLAY_OPACITY: config.opacity = u8(value); return;
        case OPT_XRAY_CUT_LAYERS:      config.cutLayers = u8(value); break;

        case OPT_XRAY_CHANNEL0:
        case OPT_XRAY_CHANNEL1:
        case OPT_XRAY_CHANNEL2:
        case OPT_XRAY_CHANNEL3:
        case OPT_XRAY_CHANNEL4:
        case OPT_XRAY_CHANNEL5:
        case OPT_XRAY_CHANNEL6:
        case OPT_XRAY_CHANNEL7:
        case OPT_XRAY_CHANNEL8:

            config.channel[opt - OPT_XRAY_CHANNEL0] = bool(value);
            break;

        case OPT_XRAY_COLOR0:
        case OPT_XRAY_COLOR1:
        case OPT_XRAY_COLOR2:
        case OPT_XRAY_COLOR3:
        case OPT_XRAY_COLOR4:
        case OPT_XRAY_COLOR5:
        case OPT_XRAY_COLOR6:
        case OPT_XRAY_COLOR7:
        case OPT_XRAY_COLOR8:

            config.color[opt - OPT_XRAY_COLOR0] = u32(value);
            break;

        default:
            fatalError;
    }

    // Update the texture. This matters if the emulator is paused
    refresh();
}

}
