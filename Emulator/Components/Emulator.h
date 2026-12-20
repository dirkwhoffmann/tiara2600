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

#include "Atari.h"
#include "Defaults.h"
#include "EmulatorTypes.h"
#include "Host.h"
#include "Thread.h"
#include "CmdQueue.h"
#include <functional>
#include <future>

namespace tiara {

class Tiara;

class Emulator : public Thread, public Synchronizable,
public Inspectable<EmulatorInfo, EmulatorMetrics> {

    friend class API;
    friend class Tiara;

public:

    // The virtual Atari
    Atari main = Atari(*this, 0);

    // The run-ahead instance
    Atari ahead = Atari(*this, 1);

private:

    // Used to sync the thread
    Cycle baseCycle = 0;

    // Indicates if the run-ahead instance needs to be updated
    bool isDirty = true;

    // Keeps track of the number of recreated run-ahead instances
    isize clones = 0;

public:

    // User default settings
    static Defaults defaults;

    // Incoming external events
    CmdQueue cmdQueue;


    //
    // Methods
    //

public:

    Emulator();
    ~Emulator();

    // Launches the emulator thread
    void launch(const void *listener, Callback *func);

    // Initializes all components
    void initialize();

    // Forces to recreate the run-ahead instance in the next frame
    void markAsDirty() { isDirty = true; }


    //
    // Methods from CoreComponent
    //

public:

    const char *objectName() const override { return "Emulator"; }

private:

    void _dump(Category category, std::ostream& os) const override;


    //
    // Methods from Inspectable
    //

public:

    void cacheInfo(EmulatorInfo &result) const override;
    void cacheMetrics(EmulatorMetrics &result) const override;


    //
    // Main API for configuring the emulator
    //

public:

    // Queries an option
    i64 get(Opt opt, isize objid = 0) const;

    // Checks an option
    void check(Opt opt, i64 value, const std::vector<isize> objids = { });

    // Sets an option
    void set(Opt opt, i64 value, const std::vector<isize> objids = { });

    // Convenience wrappers
    void set(Opt opt, const string &value, const std::vector<isize> objids = { });
    void set(const string &opt, const string &value, const std::vector<isize> objids = { });

    // Configures the emulator to match a specific C64 model
    // [[deprecated]] void set(C64Model model);

    // Powers off and resets the emulator to it's initial state
    void revertToFactorySettings();


    //
    // Methods from Thread
    //

private:

    void update() override;
    bool shouldWarp();
    isize missingFrames() const override;
    void computeFrame() override;
    void resync() override;

    void _powerOn() override { main.powerOn(); }
    void _powerOff() override { main.powerOff(); }
    void _pause() override { main.pause(); }
    void _run() override { main.run(); }
    void _halt() override { main.halt(); }
    void _warpOn() override { main.warpOn(); }
    void _warpOff() override { main.warpOff(); }
    void _trackOn() override { main.trackOn(); }
    void _trackOff() override { main.trackOff(); }

    void checkReady() override;

public:

    //  double refreshRate() const override;


    //
    // Managing the run-ahead instance
    //

private:

    // Clones the run-ahead instance
    void cloneRunAheadInstance();

    // Clones the run-ahead instance and fast forwards it to the proper frame
    void recreateRunAheadInstance();


    //
    // Execution control
    //

public:

    void hardReset();
    void softReset();
    void stepCycle();
    void stepInto();
    void stepOver();
    void finishLine();
    void finishFrame();


    //
    // Audio and Video
    //

    u32 *getTexture() const;
    u32 *getDmaTexture() const;


    //
    // RSCommand queue
    //

public:

    // Feeds a command into the command queue
    void put(const Command &cmd);
    void put(const Command &cmd, CmdQueue::Completion completion);
    void put(Cmd type, i64 payload) { put (Command(type, payload)); }

    /* Runs a function on the emulator thread and waits until it is done. The
     * function is executed in update(), i.e., in the order of the commands
     * that were queued before, and never while a frame is computed or while
     * another thread has suspended the emulator. An exception thrown by the
     * function is passed on to the caller. Throws an Error (LAUNCH) if the
     * emulator thread is not running, because the function must not run on
     * any other thread.
     */
    void call(const std::function<void()> &fn);

    /* Queues a function for the emulator thread and returns at once. The
     * function is executed under the same conditions as in call(), but the
     * caller does not wait for it. If 'done' is given, it is called on the
     * emulator thread when the function has been carried out, with the
     * exception it threw (or null). It is also called, on the calling thread,
     * if the command queue is full and the request is dropped.
     */
    void callAsync(std::function<void()> fn, CmdQueue::Completion done = nullptr);

    /* Sends a command and returns a future that becomes ready once the
     * emulator thread has carried it out. A command that fails makes get()
     * throw the exception. This only works while the emulator thread is
     * running: a thread that polls nothing never fulfills the promise.
     */
    std::future<void> send(const Command &cmd);

    /* Sends a command and waits until it has been carried out. A command that
     * fails makes this function throw the exception.
     *
     * Because waiting for a thread that does not process commands would block
     * forever, the function throws an Error (LAUNCH) if the emulator thread
     * has not been launched yet, is halted or suspended by the calling
     * thread, or if the function is called from the emulator thread itself.
     */
    void sendAndWait(const Command &cmd);


    //
    // Debugging
    //

public:

    // Gets or sets an internal debug variable (only available in debug builds)
    static int getDebugVariable(DebugFlag flag);
    static void setDebugVariable(DebugFlag flag, bool val);
};

}
