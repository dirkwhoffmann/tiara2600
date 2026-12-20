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
#include "Emulator.h"
#include "Option.h"

namespace tiara {

// Perform some consistency checks
static_assert(sizeof(i8 ) == 1, "i8  size mismatch");
static_assert(sizeof(i16) == 2, "i16 size mismatch");
static_assert(sizeof(i32) == 4, "i32 size mismatch");
static_assert(sizeof(i64) == 8, "i64 size mismatch");
static_assert(sizeof(u8 ) == 1, "u8  size mismatch");
static_assert(sizeof(u16) == 2, "u16 size mismatch");
static_assert(sizeof(u32) == 4, "u32 size mismatch");
static_assert(sizeof(u64) == 8, "u64 size mismatch");

Defaults
Emulator::defaults;

Emulator::Emulator()
{

}

Emulator::~Emulator()
{
    halt();
}

void
Emulator::launch(const void *listener, Callback *func)
{
    // Initialize the emulator if needed
    if (!isInitialized()) initialize();

    // Connect the listener to the message queue of the main instance
    main.msgQueue.setListener(listener, func);

    // Disable the message queue of the run-ahead instance
    ahead.msgQueue.disable();

    // Launch the emulator thread
    Thread::launch();
}

void
Emulator::initialize()
{
    // Make sure this function is only called once
    if (isInitialized()) throw CoreError(CoreError::NOT_LAUNCHED, "The emulator is already initialized.");

    // Initialize all components
    main.initialize();
    ahead.initialize();

    // Setup the default configuration
    revertToFactorySettings();

    // Switch state
    state = newState = ExecState::OFF;
    assert(isInitialized());
}

void
Emulator::hardReset()
{
    main.hardReset();
}

void
Emulator::softReset()
{
    main.softReset();
}

void
Emulator::stepCycle()
{
    if (isRunning()) return;

    main.setFlag(RL::STEP_CYCLE);
    run();
}

void
Emulator::stepInto()
{
    if (isRunning()) return;

    main.stepTo = { };
    main.setFlag(RL::STEP_INSTRUCTION);
    run();
}

void 
Emulator::stepOver()
{
    if (isRunning()) return;

    main.stepTo = main.cpu.getAddressOfNextInstruction();
    main.setFlag(RL::STEP_INSTRUCTION);
    run();
}

void
Emulator::finishLine()
{
    if (isRunning()) return;

    main.setFlag(RL::STEP_LINE);
    run();
}

void
Emulator::finishFrame()
{
    if (isRunning()) return;

    main.setFlag(RL::STEP_FRAME);
    run();
}

void
Emulator::revertToFactorySettings()
{
    // Setup the default configuration
    main.resetConfig();
    ahead.resetConfig();

    // Perform a hard reset
    main.hardReset();
    ahead.hardReset();
}

u32 *
Emulator::getTexture() const
{
    return main.config.runAhead && isRunning() ?
    ahead.videoPort.getTexture() :
    main.videoPort.getTexture();
}

u32 *
Emulator::getDmaTexture() const
{
    return main.config.runAhead && isRunning() ?
    ahead.videoPort.getDmaTexture() :
    main.videoPort.getDmaTexture();
}

void
Emulator::put(const Command &cmd)
{
    cmdQueue.put(cmd);
}

void
Emulator::put(const Command &cmd, CmdQueue::Completion completion)
{
    cmdQueue.put(cmd, std::move(completion));
}

std::future<void>
Emulator::send(const Command &cmd)
{
    // The promise travels with the handler. If the handler is destroyed
    // without having been called, get() throws std::future_error.
    auto promise = std::make_shared<std::promise<void>>();
    auto future = promise->get_future();

    cmdQueue.put(cmd, [promise](std::exception_ptr error) {

        if (error) { promise->set_exception(error); } else { promise->set_value(); }
    });

    return future;
}

void
Emulator::call(const std::function<void()> &fn)
{
    // Throws if the emulator thread cannot carry out the request (see sendAndWait)
    sendAndWait(Command(Cmd::CALL, i64(0), i64(&fn)));
}

void
Emulator::callAsync(std::function<void()> fn, CmdQueue::Completion done)
{
    /* The function must outlive this call. It is kept alive by the completion
     * handler, which the queue holds until the command has been carried out
     * or dropped, so that nobody has to take care of freeing it.
     */
    auto holder = std::make_shared<std::function<void()>>(std::move(fn));

    put(Command(Cmd::CALL, i64(0), i64(holder.get())),
        [holder, done = std::move(done)](std::exception_ptr error) {

        if (done) done(error);
    });
}

void
Emulator::sendAndWait(const Command &cmd)
{
    // Refuse to wait if the command would never be carried out
    if (isEmulatorThread()) {
        throw CoreError(CoreError::NOT_LAUNCHED, "The emulator thread cannot wait for itself.");
    }
    if (!isLaunched()) {
        throw CoreError(CoreError::NOT_LAUNCHED, "The emulator thread has not been launched.");
    }
    if (isHalted()) {
        throw CoreError(CoreError::NOT_LAUNCHED, "The emulator thread has been halted.");
    }
    // The command would never be carried out while this thread keeps the emulator suspended
    if (isSuspendedByCurrentThread()) {
        throw CoreError(CoreError::NOT_LAUNCHED, "The emulator thread is suspended by the calling thread.");
    }

    auto future = send(cmd);

    // The thread sleeps between frames, so nudge it rather than wait for it
    wakeUp();

    // Wait, but keep an eye on the thread, which might halt in the meantime
    while (future.wait_for(std::chrono::milliseconds(50)) != std::future_status::ready) {

        if (isHalted()) throw CoreError(CoreError::NOT_LAUNCHED, "The emulator thread has been halted.");
    }

    // Rethrows the exception of a failed command
    future.get();
}

/*
void
Emulator::process(const Command &cmd)
{

}
*/

i64
Emulator::get(Opt opt, isize objid) const
{
    return main.get(opt, objid);
}

void
Emulator::check(Opt opt, i64 value, const std::vector<isize> objids)
{
    return main.check(opt, value, objids);
}

void
Emulator::set(Opt opt, i64 value, const std::vector<isize> objids)
{
    return main.set(opt, value, objids);
}

void
Emulator::set(Opt opt, const string &value, const std::vector<isize> objids)
{
    return main.set(opt, value, objids);
}

void
Emulator::set(const string &opt, const string &value, const std::vector<isize> objids)
{
    return main.set(opt, value, objids);
}

void
Emulator::update()
{
    // Switch warp mode on or off
    // Source 7 lies outside the public range (0...6), so clients cannot interfere
    shouldWarp() ? warpOn(7) : warpOff(7);

    // Mark the run-ahead instance dirty when the command queue has entries
    isDirty |= !cmdQueue.empty;

    // Process all commands
    main.update(cmdQueue);
}

bool
Emulator::shouldWarp()
{
    auto &config = main.getConfig();

    switch (config.warpMode) {

        case Warp::AUTO:     return false;
        case Warp::NEVER:    return false;
        case Warp::ALWAYS:   return true;

        default:
            fatalError;
    }
}

isize
Emulator::missingFrames() const
{
    auto &config = main.getConfig();
    auto &traits = main.tia.getTraits();

    // In VSYNC mode, compute exactly one frame per wakeup call
    if (config.vsync) return 1;

    // Compute the elapsed time and elapsed cycles
    auto elapsedTime = utl::Time::now() - baseTime;
    auto elapsedCycles = main.cpu.clock - baseCycle;

    // Compute the number of missing cycles
    auto targetCycle = Cycle(elapsedTime.asSeconds() * main.refreshRate() * traits.cpuCyclesPerFrame);
    auto missingCycles = targetCycle - elapsedCycles;

    // Compute the number of missing frames
    return isize(missingCycles / traits.cpuCyclesPerFrame);
}

void
Emulator::computeFrame()
{
    auto &config = main.getConfig();

    if (config.runAhead) {

        try {

            // Run the main instance
            main.computeFrame();

            // Recreate the run-ahead instance if necessary
            if (isDirty || RUA_ON_STEROIDS) recreateRunAheadInstance();

            // Run the runahead instance
            ahead.computeFrame();

        } catch (StateChangeException &) {

            isDirty = true;
            throw;
        }

    } else {

        // Only run the main instance
        main.computeFrame();
    }
}

void
Emulator::resync()
{
    Thread::resync();
    baseCycle = main.cpu.clock;
}

void
Emulator::cloneRunAheadInstance()
{
    clones++;

    // Recreate the runahead instance from scratch
    ahead = main; isDirty = false;

    if (RUA_CHECKSUM && ahead != main) {

        main.diff(ahead);
        fatal("Corrupted run-ahead clone detected");
    }
}

void
Emulator::recreateRunAheadInstance()
{
    auto &config = main.getConfig();

    // Clone the main instance
    if (RUA_DEBUG) {
        utl::StopWatch watch("Run-ahead: Clone");
        cloneRunAheadInstance();
    } else {
        cloneRunAheadInstance();
    }

    // Advance to the proper frame
    if (RUA_DEBUG) {
        utl::StopWatch watch("Run-ahead: Fast-forward");
        ahead.fastForward(config.runAhead - 1);
    } else {
        ahead.fastForward(config.runAhead - 1);
    }
}

void
Emulator::checkReady()
{
    main.checkReady();
}

int
Emulator::getDebugVariable(DebugFlag flag)
{
#ifdef RELEASEBUILD

    throw CoreError(CoreError::OPT_UNSUPPORTED, "Debug variables are only accessible in debug builds.");

#else

    switch (flag) {

        case DebugFlag::XFILES:           return XFILES;
        case DebugFlag::CNF_DEBUG:        return CNF_DEBUG;
        case DebugFlag::DEF_DEBUG:        return DEF_DEBUG;

        case DebugFlag::RUN_DEBUG:        return RUN_DEBUG;
        case DebugFlag::TIM_DEBUG:        return TIM_DEBUG;
        case DebugFlag::WARP_DEBUG:       return WARP_DEBUG;
        case DebugFlag::CMD_DEBUG:        return CMD_DEBUG;
        case DebugFlag::MSG_DEBUG:        return MSG_DEBUG;
        case DebugFlag::SNP_DEBUG:        return SNP_DEBUG;

        case DebugFlag::RUA_DEBUG:        return RUA_DEBUG;
        case DebugFlag::RUA_CHECKSUM:     return RUA_CHECKSUM;
        case DebugFlag::RUA_ON_STEROIDS:  return RUA_ON_STEROIDS;

        case DebugFlag::CPU_DEBUG:        return CPU_DEBUG;
        case DebugFlag::IRQ_DEBUG:        return IRQ_DEBUG;

        case DebugFlag::MEM_DEBUG:        return MEM_DEBUG;

        case DebugFlag::TIA_DEBUG:        return TIA_DEBUG;
        case DebugFlag::TIA_REG_DEBUG:    return TIA_REG_DEBUG;
        case DebugFlag::AUD_DEBUG:        return AUD_DEBUG;
        case DebugFlag::AUDREG_DEBUG:     return AUDREG_DEBUG;
        case DebugFlag::AUDBUF_DEBUG:     return AUDBUF_DEBUG;
        case DebugFlag::AUDVOL_DEBUG:     return AUDVOL_DEBUG;

        case DebugFlag::PIA_DEBUG:        return PIA_DEBUG;
        case DebugFlag::PIA_REG_DEBUG:    return PIA_REG_DEBUG;

        case DebugFlag::CRT_DEBUG:        return CART_DEBUG;
        case DebugFlag::FILE_DEBUG:       return FILE_DEBUG;

        case DebugFlag::JOY_DEBUG:        return JOY_DEBUG;
        case DebugFlag::DRV_DEBUG:        return DRV_DEBUG;
        case DebugFlag::PRT_DEBUG:        return PRT_DEBUG;
        case DebugFlag::EXP_DEBUG:        return EXP_DEBUG;
        case DebugFlag::USR_DEBUG:        return USR_DEBUG;

        case DebugFlag::REU_DEBUG:        return REU_DEBUG;
        case DebugFlag::SCK_DEBUG:        return SCK_DEBUG;
        case DebugFlag::SRV_DEBUG:        return SRV_DEBUG;

        case DebugFlag::FORCE_SNAP_TOO_OLD:       return FORCE_SNAP_TOO_OLD;
        case DebugFlag::FORCE_SNAP_TOO_NEW:       return FORCE_SNAP_TOO_NEW;
        case DebugFlag::FORCE_SNAP_IS_BETA:       return FORCE_SNAP_IS_BETA;
        case DebugFlag::FORCE_SNAP_CORRUPTED:     return FORCE_SNAP_CORRUPTED;
        case DebugFlag::FORCE_CRT_UNKNOWN:        return FORCE_CRT_UNKNOWN;
        case DebugFlag::FORCE_CRT_UNSUPPORTED:    return FORCE_CRT_UNSUPPORTED;

        default:
            throw CoreError(CoreError::OPT_UNSUPPORTED,
                        "Unhandled debug variable: " + string(DebugFlagEnum::key(flag)));
    }

#endif
}

void
Emulator::setDebugVariable(DebugFlag flag, bool val)
{
#ifdef RELEASEBUILD

    throw CoreError(CoreError::OPT_UNSUPPORTED, "Debug variables are only accessible in debug builds.");

#else

    switch (flag) {

        case DebugFlag::XFILES:           XFILES          = val; break;
        case DebugFlag::CNF_DEBUG:        CNF_DEBUG       = val; break;
        case DebugFlag::DEF_DEBUG:        DEF_DEBUG       = val; break;

        case DebugFlag::RUN_DEBUG:        RUN_DEBUG       = val; break;
        case DebugFlag::TIM_DEBUG:        TIM_DEBUG       = val; break;
        case DebugFlag::WARP_DEBUG:       WARP_DEBUG      = val; break;
        case DebugFlag::CMD_DEBUG:        CMD_DEBUG       = val; break;
        case DebugFlag::MSG_DEBUG:        MSG_DEBUG       = val; break;
        case DebugFlag::SNP_DEBUG:        SNP_DEBUG       = val; break;

        case DebugFlag::RUA_DEBUG:        RUA_DEBUG       = val; break;
        case DebugFlag::RUA_CHECKSUM:     RUA_CHECKSUM    = val; break;
        case DebugFlag::RUA_ON_STEROIDS:  RUA_ON_STEROIDS = val; break;

        case DebugFlag::CPU_DEBUG:        CPU_DEBUG       = val; break;
        case DebugFlag::IRQ_DEBUG:        IRQ_DEBUG       = val; break;

        case DebugFlag::MEM_DEBUG:        MEM_DEBUG       = val; break;

        case DebugFlag::TIA_DEBUG:        TIA_DEBUG       = val; break;
        case DebugFlag::TIA_REG_DEBUG:    TIA_REG_DEBUG   = val; break;
        case DebugFlag::AUD_DEBUG:        AUD_DEBUG       = val; break;
        case DebugFlag::AUDREG_DEBUG:     AUDREG_DEBUG    = val; break;
        case DebugFlag::AUDBUF_DEBUG:     AUDBUF_DEBUG    = val; break;
        case DebugFlag::AUDVOL_DEBUG:     AUDVOL_DEBUG    = val; break;

        case DebugFlag::PIA_DEBUG:       PIA_DEBUG        = val; break;
        case DebugFlag::PIA_REG_DEBUG:   PIA_REG_DEBUG    = val; break;

        case DebugFlag::CRT_DEBUG:        CART_DEBUG       = val; break;
        case DebugFlag::FILE_DEBUG:       FILE_DEBUG      = val; break;

        case DebugFlag::JOY_DEBUG:        JOY_DEBUG       = val; break;
        case DebugFlag::DRV_DEBUG:        DRV_DEBUG       = val; break;
        case DebugFlag::PRT_DEBUG:        PRT_DEBUG       = val; break;
        case DebugFlag::EXP_DEBUG:        EXP_DEBUG       = val; break;
        case DebugFlag::USR_DEBUG:        USR_DEBUG       = val; break;

        case DebugFlag::REU_DEBUG:        REU_DEBUG       = val; break;
        case DebugFlag::SCK_DEBUG:        SCK_DEBUG       = val; break;
        case DebugFlag::SRV_DEBUG:        SRV_DEBUG       = val; break;

        case DebugFlag::FORCE_SNAP_TOO_OLD:       FORCE_SNAP_TOO_OLD = val; break;
        case DebugFlag::FORCE_SNAP_TOO_NEW:       FORCE_SNAP_TOO_NEW = val; break;
        case DebugFlag::FORCE_SNAP_IS_BETA:       FORCE_SNAP_IS_BETA = val; break;
        case DebugFlag::FORCE_SNAP_CORRUPTED:     FORCE_SNAP_CORRUPTED = val; break;
        case DebugFlag::FORCE_CRT_UNKNOWN:        FORCE_CRT_UNKNOWN = val; break;
        case DebugFlag::FORCE_CRT_UNSUPPORTED:    FORCE_CRT_UNSUPPORTED = val; break;

        default:
            throw CoreError(CoreError::OPT_UNSUPPORTED,
                        "Unhandled debug variable: " + string(DebugFlagEnum::key(flag)));
    }
#endif
}

}
