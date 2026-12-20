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

#include "BasicTypes.h"
#include "BasicTypes.h"

namespace tiara {

//
// Enumerations
//

enum class SamplingMethod : long
{
    NONE,
    NEAREST,
    LINEAR,
    AVERAGE
};

#ifdef __cplusplus
struct SamplingMethodEnum : utl::Reflectable<SamplingMethodEnum, SamplingMethod>
{
    static constexpr long minVal = 0;
    static constexpr long maxVal = long(SamplingMethod::AVERAGE);

    static const char *prefix() { return "SMP"; }
    static const char *_key(SamplingMethod value)
    {
        switch (value) {

            case SamplingMethod::NONE:     return "NONE";
            case SamplingMethod::NEAREST:  return "NEAREST";
            case SamplingMethod::LINEAR:   return "LINEAR";
            case SamplingMethod::AVERAGE:  return "AVERAGE";
        }
        return "???";
    }

    static const char *help(SamplingMethod value) { return ""; }
};
#endif

}
