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
#include "Sampler.h"

namespace tiara {

void
Sampler::reset()
{
    // Clear the ringbuffer
    clear();

    // Add a dummy element to ensure the buffer is not empty
    append(0,0);
}

template <SamplingMethod method> i16
Sampler::interpolate(Cycle clock, Cycle end)
{
    /* Interploation involves two major steps. In the first step, the function
     * computes index position r1 with the following property:
     *
     *     Cycle of sample at r1 <= Target cycle < Cycle of sample at r1 + 1
     *
     * In the second step, the function interpolated between the two samples at
     * r1 and r1 + 1 based on the requested method.
     */

    assert(!isEmpty());

    isize r1 = r;
    isize r2 = next(r1);

    // Remove all outdated entries
    while (r2 != w && keys[r2] <= clock) {

        skip();
        r1 = r2;
        r2 = next(r1);
    }
    assert(!isEmpty());

    // If the buffer contains a single element, return that element
    if (r2 == w) return elements[r1];

    /*
    for (isize i = r; i != w; i = next(i)) {
        printf("key: %lld value: %hd\n", keys[i], elements[i]);
    }
    */

    // Make sure that we've selected the right sample pair
    assert(clock >= keys[r1] && clock < keys[r2]);

    // Interpolate between position r1 and r2
    if constexpr (method == SamplingMethod::NONE) {

        return elements[r1];
    }

    if constexpr (method == SamplingMethod::NEAREST) {

        return ((clock - keys[r1]) < (keys[r2] - clock)) ? elements[r1] : elements[r2];
    }

    if constexpr (method == SamplingMethod::LINEAR) {

        double dx = (double)(keys[r2] - keys[r1]);
        double dy = (double)(elements[r2] - elements[r1]);
        double weight = (double)(clock - keys[r1]) / dx;

        return (i16)(elements[r1] + weight * dy);
    }

    if constexpr (method == SamplingMethod::AVERAGE) {

        if (end <= clock) return elements[r1];

        // Weight each value with the number of cycles it lasts
        i64 sum = 0;
        Cycle from = clock;
        isize i = r1;

        for (isize j = r2; j != w && keys[j] < end; i = j, j = next(j)) {

            sum += i64(elements[i]) * i64(keys[j] - from);
            from = keys[j];
        }
        sum += i64(elements[i]) * i64(end - from);

        return (i16)(sum / i64(end - clock));
    }
}

template i16 Sampler::interpolate<SamplingMethod::NONE>(Cycle clock, Cycle end);
template i16 Sampler::interpolate<SamplingMethod::NEAREST>(Cycle clock, Cycle end);
template i16 Sampler::interpolate<SamplingMethod::LINEAR>(Cycle clock, Cycle end);
template i16 Sampler::interpolate<SamplingMethod::AVERAGE>(Cycle clock, Cycle end);

}
