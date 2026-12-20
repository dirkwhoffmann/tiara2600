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

#include "CoreConfig.h"
#include <cstring>
#include <iostream>

namespace tiara {

struct Void { };

/** Inspection interface
 *
 *  The purpose of the inspection interface is to provide functions for
 *  recording portions of the emulator's current state and returning them to
 *  the caller. All components record two different kinds of information:
 *  Infos and statistics. Infos comprise the values of important variables that
 *  are used internally by the component. Examples of statistical information
 *  are the average PIA activity or the current fill level of the audio buffer.
 */
template <typename T1, typename T2 = Void>
class Inspectable {

protected:
    
    mutable T1 info;
    mutable T2 stats;

public:

    Inspectable() { }
    virtual ~Inspectable() = default;

    T1 &getInfo() const {

        cacheInfo(info);
        return info;
    }

    T1 &getCachedInfo() const {

        return info;
    }

    T2 &getMetrics() const {

        cacheMetrics(stats);
        return stats;
    }

    T2 &getCachedMetrics() const {

        return stats;
    }

    virtual void clearMetrics() {

        memset(&stats, 0, sizeof(stats));
    }

    virtual void record() const {

        cacheInfo(info);
        cacheMetrics(stats);
    }

private:

    virtual void cacheInfo(T1 &result) const { };
    virtual void cacheMetrics(T2 &result) const { };
};

}
