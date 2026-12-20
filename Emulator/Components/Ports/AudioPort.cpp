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
#include "Emulator.h"

namespace tiara {

bool
AudioPort::isMuted() const
{
    if (volL.isFading() || volR.isFading()) return false;
    return volL + volR == 0.0 || vol[0] + vol[1] == 0.0;
}

void
AudioPort::synthesize(Cycle target)
{
    assert(target > clock);

    // Do not synthesize anything if this is the run-ahead instance
    if (atari.objid != 0) return;

    // Determine the number of elapsed cycles per audio sample
    double cps = double(atari.clockFrequency()) / sampleRate();

    // Determine how many samples we need to produce
    double exact = (double)(target - clock) / cps + fraction;

    // Extract the integer part and remember the rest
    double count; fraction = std::modf(exact, &count);

    // Synthesize samples
    synthesize((long)count, cps);

    clock = target;
}

void
AudioPort::synthesize(long count, double cyclesPerSample)
{
    if (muted != isMuted()) {

        // Remember the new state
        muted = isMuted();

        // Send the MUTE message
        msgQueue.put(Msg::MUTE, muted);
    }

    stream.mutex.lock();

    // Check for a buffer overflow
    if (stream.count() + count >= stream.cap()) handleBufferOverflow();

    // Check if we can take a fast path
    /*
    if (config.idleFastPath) {

        if (muted) {

            // Fill with zeroes
            for (isize i = 0; i < count; i++) stream.write( SamplePair { 0, 0 } );
            stats.idleSamples += count;
            stream.mutex.unlock();
            return;
        }
        if (!sampler[0].isActive() && !sampler[1].isActive()) {

            // Repeat the most recent sample
            auto latest = stream.isEmpty() ? SamplePair() : stream.latest();
            for (isize i = 0; i < count; i++) stream.write(latest);
            stats.idleSamples += count;
            stream.mutex.unlock();
            return;
        }
    }
    */

    // Take the slow path

    switch (config.sampling) {

        case SamplingMethod::NONE:      synthesize <SamplingMethod::NONE>    (count, cyclesPerSample); break;
        case SamplingMethod::NEAREST:   synthesize <SamplingMethod::NEAREST> (count, cyclesPerSample); break;
        case SamplingMethod::LINEAR:    synthesize <SamplingMethod::LINEAR>  (count, cyclesPerSample); break;
        case SamplingMethod::AVERAGE:   synthesize <SamplingMethod::AVERAGE> (count, cyclesPerSample); break;

        default:
            fatalError;
    }

    stream.mutex.unlock();
}

template <SamplingMethod method> void
AudioPort::synthesize(long count, double cyclesPerSample)
{
    assert(count > 0);

    // Amplitude of the loudest signal at a master volume of 50%
    constexpr float amplitude = 0.3f;

    // Cutoff frequency of the high-pass filter in Hz
    constexpr double cutoff = 10.0;

    // Maximum value of a TIA sample (16 * AUDV)
    constexpr float maxSample = 240.0f;

    float vol0 = vol[0]; float pan0 = pan[0];
    float vol1 = vol[1]; float pan1 = pan[1];
    bool fading = volL.isFading() || volR.isFading();
    double cycle = (double)clock;
    auto decay = float(1.0 - 2.0 * M_PI * cutoff / sampleRate());

    auto process = [&](isize side, float x) {

        /* The outputs of both channels are connected. Together with a resistor
         * on the main board, they form a voltage divider. That's why two
         * channels are less than twice as loud as a single one.
         */
        x = 2.0f * x / (1.0f + x);

        // Remove the direct component
        auto &f = filter[side];
        f.y = x - f.x + decay * f.y;
        f.x = x;
        return f.y;
    };

    for (isize i = 0; i < count; i++) {

        // Normalize both channels to the range 0 ... 1
        float ch0 = sampler[0].interpolate <method> (Cycle(cycle), Cycle(cycle + cyclesPerSample)) / maxSample * vol0;
        float ch1 = sampler[1].interpolate <method> (Cycle(cycle), Cycle(cycle + cyclesPerSample)) / maxSample * vol1;

        // Compute left and right channel output
        float l = process(0, ch0 * (1 - pan0) + ch1 * (1 - pan1));
        float r = process(1, ch0 * pan0 + ch1 * pan1);

        // Modulate the master volume
        if (fading) { volL.shift(); volR.shift(); }

        // Apply master volume
        l = std::clamp(l * amplitude * volL, -1.0f, 1.0f);
        r = std::clamp(r * amplitude * volR, -1.0f, 1.0f);

        // Write sample into ringbuffer
        stream.write( SamplePair { float(l), float(r) } );

        cycle += cyclesPerSample;
    }

    stats.producedSamples += count;
}

void
AudioPort::handleBufferUnderflow()
{
    // There are two common scenarios in which buffer underflows occur:
    //
    // (1) The consumer runs slightly faster than the producer.
    // (2) The producer is halted or not startet yet.

    // Wipe out the buffer and reset the write pointer
    stream.clear(SamplePair{0,0});
    stream.alignWritePtr();

    // Determine the elapsed seconds since the last pointer adjustment
    auto elapsedTime = utl::Time::now() - lastAlignment;
    lastAlignment = utl::Time::now();

    // Check for condition (1)
    if (elapsedTime.asSeconds() > 10.0) {

        /*
        // Increase the sample rate based on what we've measured
        sampleRateCorrection += count() / elapsedTime.asSeconds();
         */
        stats.bufferUnderflows++;
        logmsg(LOG_WARN, "Last underflow: %f seconds ago\n", elapsedTime.asSeconds());
        // logmsg(LOG_WARN, "New sample rate correction: %f\n", sampleRateCorrection);
    }
}

void
AudioPort::handleBufferOverflow()
{
    // There are two common scenarios in which buffer overflows occur:
    //
    // (1) The consumer runs slightly slower than the producer
    // (2) The consumer is halted or not startet yet

    // Reset the write pointer
    stream.alignWritePtr();

    // Determine the number of elapsed seconds since the last adjustment
    auto elapsedTime = utl::Time::now() - lastAlignment;
    lastAlignment = utl::Time::now();

    // Adjust the sample rate, if condition (1) holds
    if (elapsedTime.asSeconds() > 10.0) {

        /*
        // Decrease the sample rate based on what we've measured
        sampleRateCorrection -= count() / elapsedTime.asSeconds();
         */
        stats.bufferOverflows++;
        logmsg(LOG_WARN, "Last overflow: %f seconds ago\n", elapsedTime.asSeconds());
        // logmsg(LOG_WARN, "New sample rate correction: %f\n", sampleRateCorrection);
    }
}

void
AudioPort::fadeOut()
{
    stream.eliminateCracks();
    volL.current = 0;
    volR.current = 0;
}

void
AudioPort::eofHandler()
{
    if (cpu.clock > 1024) synthesize(cpu.clock - 1024);
}

isize
AudioPort::copyMono(float *buffer, isize n)
{
    // Record request to allow automatic sample-rate detection
    recordRequest(n);

    // Copy sound samples
    auto cnt = stream.copyMono(buffer, n);
    stats.consumedSamples += cnt;

    // Check for a buffer underflow
    if (cnt < n) handleBufferUnderflow();

    return cnt;
}

isize
AudioPort::copyStereo(float *left, float *right, isize n)
{
    // Record request to allow automatic sample-rate detection
    recordRequest(n);

    // Copy sound samples
    auto cnt = stream.copyStereo(left, right, n);
    stats.consumedSamples += cnt;

    // Check for a buffer underflow
    if (cnt < n) handleBufferUnderflow();

    return cnt;
}

isize
AudioPort::copyInterleaved(float *buffer, isize n)
{
    // Record request to allow automatic sample-rate detection
    recordRequest(n);

    // Copy sound samples
    auto cnt = stream.copyInterleaved(buffer, n);
    stats.consumedSamples += cnt;

    // Check for a buffer underflow
    if (cnt < n) handleBufferUnderflow();

    return cnt;
}

void
AudioPort::recordRequest(isize n)
{
    static isize cnt = 0;
    static utl::Time base = utl::Time::now();

    SYNCHRONIZED

    if (cnt >= 16384) {

        if (requests.isFull()) (void)requests.read();
        requests.write((double)cnt / (utl::Time::now() - base).asSeconds());

        // debug(true, "Predicted frequency: %f\n", requests.latest());

        cnt = 0;
        base = utl::Time::now();
    }

    cnt += n;
}

double
AudioPort::sampleRate() const
{
    SYNCHRONIZED

    // Get the sample rate from the host
    double result = host.getConfig().sampleRate;

    // Predict the sample rate if the host provides none
    if (result == 0.0) result = predictSampleRate();

    // Use a default value if the prediction failed
    if (result == 0.0) result = 44100;

    return result;
}

double
AudioPort::predictSampleRate() const
{
    if (requests.isEmpty()) return 0.0;

    // Right now, we only use the latest ring buffer element.
    // Another possibility would be to interpolate all recorded entries
    double frequency = requests.latest();
    return frequency;
}

}
