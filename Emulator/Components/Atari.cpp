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
#include "utl/abilities/Hashable.h"
#include "utl/io.h"
#include <algorithm>
#include <queue>
#include "utl/io/IOError.h"
#include "Suspension.h"

namespace tiara {

string
Atari::version()
{
    string result;

    result = std::to_string(VER_MAJOR) + "." + std::to_string(VER_MINOR);
    if constexpr (VER_SUBMINOR > 0) result += "." + std::to_string(VER_SUBMINOR);
    if constexpr (VER_BETA > 0) result += 'b' + std::to_string(VER_BETA);

    return result;
}

string
Atari::snapshotVersion()
{
    string result;

    result = std::to_string(SNP_MAJOR) + "." + std::to_string(SNP_MINOR);
    if constexpr (SNP_SUBMINOR > 0) result += "." + std::to_string(SNP_SUBMINOR);
    if constexpr (SNP_BETA > 0) result += 'b' + std::to_string(SNP_BETA);

    return result;
}

string
Atari::build()
{
    string db = debugBuild ? " [DEBUG BUILD]" : "";

    return version() + db + " (" + __DATE__ + " " + __TIME__ + ")";
}

const char *
Atari::eventName(EventSlot slot, EventID id)
{
    assert(EventSlotEnum::isValid(slot));

    switch (slot) {

        case SLOT_PIA:

            switch (id) {
                case EVENT_NONE:    return "none";
                case PIA_TICK:      return "PIA_TICK";
                case PIA_EXPIRE:    return "PIA_EXPIRE";
                default:            return "*** INVALID ***";
            }
            break;

        case SLOT_SEC:

            switch (id) {

                case EVENT_NONE:    return "none";
                case SEC_TRIGGER:   return "SEC_TRIGGER";
                default:            return "*** INVALID ***";
            }
            break;

        case SLOT_TER:

            switch (id) {

                case EVENT_NONE:    return "none";
                case TER_TRIGGER:   return "TER_TRIGGER";
                default:            return "*** INVALID ***";
            }
            break;

        case SLOT_RSH:

            switch (id) {

                case EVENT_NONE:        return "none";
                case RSH_WAKEUP:        return "RSH_WAKEUP";
                default:                return "*** INVALID ***";
            }
            break;

        case SLOT_SWI:

            switch (id) {

                case EVENT_NONE:    return "none";
                case SWI_ON:        return "SWI_ON";
                case SWI_OFF:       return "SWI_OFF";
                default:            return "*** INVALID ***";
            }
            break;

        case SLOT_SRV:

            switch (id) {

                case EVENT_NONE:        return "none";
                case SRV_LAUNCH_DAEMON: return "SRV_LAUNCH_DAEMON";
                default:                return "*** INVALID ***";
            }
            break;

        case SLOT_BTR:

            switch (id) {

                case EVENT_NONE:    return "none";
                case BTR_TRIGGER:   return "BTR_TRIGGER";
                default:            return "*** INVALID ***";
            }
            break;

        case SLOT_INS:

            switch (id) {

                case EVENT_NONE:    return "none";
                case INS_ATARI:     return "INS_ATARI";
                case INS_CPU:       return "INS_CPU";
                case INS_MEM:       return "INS_MEM";
                case INS_TIA:       return "INS_TIA";
                case INS_PIA:       return "INS_PIA";
                case INS_EVENTS:    return "INS_EVENTS";
                default:            return "*** INVALID ***";
            }
            break;

        default:
            fatalError;
    }
}

string
Atari::prefix(long level, const std::source_location &loc) const
{
    constexpr isize verbosity = 4;

    std::string result;
    result.reserve(256);

    if (level == LOG_DEBUG && verbosity) {

        // Run-ahead prefix
        if (objid == 1) {
            result += "[Run-ahead] ";
        }

        // verbosity >= 3: frame & position
        if constexpr (verbosity >= 3) {
            char buffer[64];
            std::snprintf(buffer, sizeof(buffer),
                          "[%lld] (%3d,%3d) ",
                          (long long)frame, int(tia.getY()), int(tia.getX()));
            result += buffer;
        }

        // verbosity >= 4: CPU PC
        if constexpr (verbosity >= 4) {
            char buffer[32];
            std::snprintf(buffer, sizeof(buffer),
                          "%04X ",
                          cpu.getPC0());
            result += buffer;
        }

        return result;

    } else {

        return CoreObject::prefix(level, loc);
    }
}

void
Atari::_didReset(bool hard)
{
    flags |= RL::SYNC_THREAD;

    // Inform the GUI
    msgQueue.put(Msg::RESET);
}

void
Atari::initialize()
{
    CoreComponent::initialize();
}

void
Atari::operator << (SerResetter &worker)
{
    auto insEvent = eventid[SLOT_INS];

    // Reset all items
    serialize(worker);

    // Initialize all event slots
    for (isize i = 0; i < SLOT_COUNT; i++) {

        trigger[i] = NEVER;
        eventid[i] = (EventID)0;
        data[i] = 0;
    }

    // Schedule initial events
    scheduleRel<SLOT_SRV>(Atari::sec(0.5), SRV_LAUNCH_DAEMON);
    if (insEvent) scheduleRel <SLOT_INS> (0, insEvent);

    flags = 0;
}

double
Atari::nativeRefreshRate() const
{
    return tia.getTraits().fps;
}

i64
Atari::nativeClockFrequency() const
{
    return tia.getTraits().cpuFrequency;
}

double
Atari::refreshRate() const
{
    if (config.vsync) {

        return double(host.getOption(Opt::HOST_REFRESH_RATE));

    } else {

        auto boost = config.speedBoost ? config.speedBoost : 100;
        return nativeRefreshRate() * boost / 100.0;
    }
}

i64
Atari::clockFrequency() const
{
    auto boost = config.speedBoost ? config.speedBoost : 100;
    return nativeClockFrequency() * boost / 100;
}

void
Atari::updateClockFrequency()
{
    auto frequency = clockFrequency();
    durationOfOneCycle = 10000000000 / frequency;
}

bool
Atari::getSlider(Slider s) const
{
    assert(SliderEnum::isValid(s));
    return slider[isize(s)];
}

void
Atari::setSlider(Slider s, bool val)
{
    setSlider(s, val, 0.0);
}

void
Atari::setSlider(Slider s, bool val, double delay)
{
    assert(SliderEnum::isValid(s));

    slider[isize(s)] = val;
    pia.updatePB();

    if (delay != 0.0) {
        scheduleRel<SLOT_SWI>(sec(delay), val ? SWI_OFF : SWI_ON, i64(s));
    }
}

void
Atari::exportConfig(const fs::path &path, bool diff) const
{
    auto fs = std::ofstream(path, std::ofstream::binary);

    if (!fs.is_open()) {
        throw IOError(IOError::FILE_CANT_WRITE, path);
    }

    exportConfig(fs, diff);
}

void
Atari::exportConfig(std::ostream &stream, bool diff) const
{
    stream << "# Tiara " << Atari::build() << "\n";
    stream << "\n";
    stream << "c64 power off\n";
    stream << "\n";
    CoreComponent::exportConfig(stream, diff);
    stream << "c64 power on\n";
}

i64
Atari::get(Opt opt, isize objid) const
{
    logmsg(LOG_CNF, "get(%s, %ld)\n", OptEnum::key(opt), objid);

    auto target = routeOption(opt, objid);
    if (target == nullptr) throw CoreError(CoreError::OPT_INV_ID);
    return target->getOption(opt);
}

void
Atari::check(Opt opt, i64 value, const std::vector<isize> objids)
{
    value = overrideOption(opt, value);

    if (objids.empty()) {

        for (isize objid = 0;; objid++) {

            auto target = routeOption(opt, objid);
            if (target == nullptr) break;

            logmsg(LOG_CNF, "check(%s, %lld, %ld)\n", OptEnum::key(opt), value, objid);
            target->checkOption(opt, value);
        }
    }
    for (auto &objid : objids) {

        logmsg(LOG_CNF, "check(%s, %lld, %ld)\n", OptEnum::key(opt), value, objid);

        auto target = routeOption(opt, objid);
        if (target == nullptr) throw CoreError(CoreError::OPT_INV_ID);

        target->checkOption(opt, value);
    }
}

void
Atari::set(Opt opt, i64 value, const std::vector<isize> objids)
{
    if (!isInitialized()) initialize();

    value = overrideOption(opt, value);

    if (objids.empty()) {

        for (isize objid = 0;; objid++) {

            auto target = routeOption(opt, objid);
            if (target == nullptr) break;

            logmsg(LOG_CNF, "set(%s, %lld, %ld)\n", OptEnum::key(opt), value, objid);
            target->setOption(opt, value);
        }
    }
    for (auto &objid : objids) {

        logmsg(LOG_CNF, "set(%s, %lld, %ld)\n", OptEnum::key(opt), value, objid);

        auto target = routeOption(opt, objid);
        if (target == nullptr) throw CoreError(CoreError::OPT_INV_ID);

        target->setOption(opt, value);
    }
}

void
Atari::set(Opt opt, const string &value, const std::vector<isize> objids)
{
    set(opt, OptionParser::parse(opt, value), objids);
}

void
Atari::set(const string &opt, const string &value, const std::vector<isize> objids)
{
    set(Opt(utl::parseEnum<OptEnum>(opt)), value, objids);
}

Configurable *
Atari::routeOption(Opt opt, isize objid)
{
    return CoreComponent::routeOption(opt, objid);
}

const Configurable *
Atari::routeOption(Opt opt, isize objid) const
{
    auto result = const_cast<Atari *>(this)->routeOption(opt, objid);
    return const_cast<const Configurable *>(result);
}

i64
Atari::overrideOption(Opt opt, i64 value) const
{
    static std::map<Opt,i64> overrides = OVERRIDES;

    if (overrides.find(opt) != overrides.end()) {

        logmsg(LOG_INFO, "Overriding option: %s = %lld\n", OptEnum::key(opt), value);
        return overrides[opt];
    }

    return value;
}

void
Atari::update(CmdQueue &queue)
{
    Command cmd;
    CmdQueue::Completion completion;
    bool cmdConfig = false;

    while (queue.poll(cmd, completion)) {

        logmsg(LOG_CMD, "Command: %s\n", CmdEnum::key(cmd.type));

        std::exception_ptr error;

        try { switch (cmd.type) {

            case Cmd::CONFIG:

                cmdConfig = true;
                emulator.set(cmd.config.option, cmd.config.value, { cmd.config.id });
                break;

            case Cmd::CONFIG_ALL:

                cmdConfig = true;
                emulator.set(cmd.config.option, cmd.config.value, { });
                break;

            case Cmd::NONE:

                // Does nothing (can be used as a barrier)
                break;

            case Cmd::HARD_RESET:
            case Cmd::SOFT_RESET:
            case Cmd::POWER_ON:
            case Cmd::POWER_OFF:
            case Cmd::RUN:
            case Cmd::PAUSE:
            case Cmd::WARP_ON:
            case Cmd::WARP_OFF:
            case Cmd::TRACK_ON:
            case Cmd::TRACK_OFF:
            case Cmd::STEP_INTO:
            case Cmd::STEP_OVER:
            case Cmd::STEP_CYCLE:
            case Cmd::FINISH_LINE:
            case Cmd::FINISH_FRAME:
            case Cmd::HALT:
            case Cmd::SET_SLIDER:
            case Cmd::INSPECTION_TARGET:

                processCommand(cmd);
                break;

            case Cmd::CPU_BRK:
            case Cmd::CPU_NMI:
             
                cpu.processCommand(cmd);
                break;

            case Cmd::MOUSE_MOVE_ABS:
            case Cmd::MOUSE_MOVE_REL:

                switch (cmd.coord.port) {

                    case PORT_1: port1.processCommand(cmd); break;
                    case PORT_2: port2.processCommand(cmd); break;
                    default: fatalError;
                }
                break;

            case Cmd::MOUSE_EVENT:
            case Cmd::JOY_EVENT:

                switch (cmd.action.port) {

                    case PORT_1: port1.processCommand(cmd); break;
                    case PORT_2: port2.processCommand(cmd); break;
                    default: fatalError;
                }
                break;

            case Cmd::RSH_EXECUTE:

                retroShell.exec();
                break;

            case Cmd::CALL:

                // The sender keeps the function alive (see Emulator::call)
                (*reinterpret_cast<const std::function<void()> *>(cmd.value2))();
                break;

            case Cmd::FOCUS:

                cmd.value ? focus() : unfocus();
                break;

            default:
                { logmsg(LOG_FATAL, "Unhandled command: %s\n", CmdEnum::key(cmd.type)); exit(1); }

        } } catch (std::exception &e) {

            logmsg(LOG_WARN, "Command: %s Exception: %s\n", CmdEnum::key(cmd.type), e.what());
            error = std::current_exception();
        }

        // Tell the sender about the outcome
        if (completion) completion(error);
    }

    // Inform the GUI about a changed machine configuration
    if (cmdConfig) { msgQueue.put(Msg::CONFIG); }

    // Inform the GUI about new RetroShell content
    if (retroShell.isDirty) { retroShell.isDirty = false; msgQueue.put(Msg::RSH_UPDATE); }
}

void
Atari::computeFrame()
{
    config.fastPaths ? computeFrame<true>() : computeFrame<false>();
}

template <bool fastPaths> void
Atari::computeFrame()
{
    if (flags & RL::SYNC_THREAD) { sofHandler(); }

    while (1) {

        auto cycle = ++cpu.clock;

        // Process all pending events. The timer counts before the CPU gets access to it.
        if (nextTrigger <= cycle) processEvents(cycle);

        // Execute the CPU
        cpu.phi2<CPUModel::MOS_6507>();

        // Execute other components
        tia.execute<fastPaths>();

        // Process pending actions
        if (flags) {

            bool pause = false;

            if (flags & RL::BREAKPOINT) {

                msgQueue.put(Msg::BREAKPOINT_REACHED, CpuMsg {u16(cpu.breakpointPC)});
                pause = true;
            }

            if (flags & RL::WATCHPOINT) {

                msgQueue.put(Msg::WATCHPOINT_REACHED, CpuMsg {u16(cpu.watchpointPC)});
                pause = true;
            }

            if (flags & RL::BEAMTRAP) {

                msgQueue.put(Msg::BEAMTRAP_REACHED, 0);
                pause = true;
            }

            if (flags & RL::STOP) {

                pause = true;
            }

            if (flags & RL::CPU_JAM) {

                msgQueue.put(Msg::CPU_JAMMED);
                pause = true;
            }

            if (flags & RL::STEP_CYCLE) {

                msgQueue.put(Msg::STEP);
                pause = true;
            }

            if (flags & RL::STEP_INSTRUCTION) {

                if (cpu.inFetchPhase()) {

                    if (!stepTo.has_value() || stepTo == cpu.getPC0()) {

                        clearFlag(RL::STEP_INSTRUCTION);
                        msgQueue.put(Msg::STEP);
                        pause = true;
                    }
                }
            }

            if (flags & RL::STEP_LINE) {

                if (tia.getX() >= 226) {

                    clearFlag(RL::STEP_LINE);
                    msgQueue.put(Msg::STEP);
                    pause = true;
                }
            }

            if (flags & RL::SYNC_THREAD) {

                if (flags & RL::STEP_FRAME) {

                    clearFlag(RL::STEP_FRAME);
                    msgQueue.put(Msg::STEP);
                    pause = true;
                }
            }

            flags &= RL::STEP_INSTRUCTION | RL::STEP_LINE | RL::STEP_FRAME | RL::SYNC_THREAD;

            if (pause) {
                throw StateChangeException(i64(ExecState::PAUSED));
            }
            if (flags & RL::SYNC_THREAD) break;
        }
    }
}

void 
Atari::fastForward(isize frames)
{
    auto target = frame + frames;

    // Execute until the target frame has been reached
    while (frame < target) computeFrame();
}

u64
Atari::getAutoInspectionMask() const
{
    return data[SLOT_INS];
}

void
Atari::setAutoInspectionMask(u64 mask)
{
    if (mask) {

        data[SLOT_INS] = mask;
        processINSEvent();

    } else {

        data[SLOT_INS] = 0;
        cancel<SLOT_INS>();
    }
}

void Atari::sofHandler()
{
    flags &= ~RL::SYNC_THREAD;

    auto oldy = tia.getY();

    tia.sofHandler();
    logicAnalyzer.sofHandler(oldy);
}

void
Atari::eofHandler()
{
    flags |= RL::SYNC_THREAD;

    frame++;

    tia.eofHandler();
    port1.paddle.eofHandler();
    port2.paddle.eofHandler();
    audioPort.eofHandler();
    videoPort.eofHandler();
    logicAnalyzer.eofHandler();
}

void
Atari::processCommand(const Command &cmd)
{
    switch (cmd.type) {

        case Cmd::SET_SLIDER:

            setSlider(cmd.slider.slider, cmd.slider.value, cmd.slider.delay);
            break;

        case Cmd::INSPECTION_TARGET:

            setAutoInspectionMask(cmd.value);
            break;

        case Cmd::HARD_RESET:

            emulator.hardReset();
            break;

        case Cmd::SOFT_RESET:

            emulator.softReset();
            break;

        case Cmd::POWER_ON:

            emulator.Thread::powerOn();
            break;

        case Cmd::POWER_OFF:

            emulator.Thread::powerOff();
            break;

        case Cmd::RUN:

            emulator.run();
            break;

        case Cmd::PAUSE:

            emulator.pause();
            break;

        case Cmd::WARP_ON:
        case Cmd::WARP_OFF:
        case Cmd::TRACK_ON:
        case Cmd::TRACK_OFF:

            if (cmd.value < 0 || cmd.value > 6) {
                throw CoreError(CoreError::OPT_INV_ARG, "0...6");
            }
            switch (cmd.type) {

                case Cmd::WARP_ON:   emulator.warpOn(isize(cmd.value)); break;
                case Cmd::WARP_OFF:  emulator.warpOff(isize(cmd.value)); break;
                case Cmd::TRACK_ON:  emulator.trackOn(isize(cmd.value)); break;
                default:            emulator.trackOff(isize(cmd.value)); break;
            }
            break;

        case Cmd::STEP_INTO:

            emulator.stepInto();
            break;

        case Cmd::STEP_OVER:

            emulator.stepOver();
            break;

        case Cmd::STEP_CYCLE:

            emulator.stepCycle();
            break;

        case Cmd::FINISH_LINE:

            emulator.finishLine();
            break;

        case Cmd::FINISH_FRAME:

            emulator.finishFrame();
            break;

        case Cmd::HALT:

            emulator.halt();
            break;

        default:
            fatalError;
    }
}

void
Atari::processEvents(Cycle cycle)
{
    //
    // Check primary slots
    //

    if (isDue<SLOT_PIA>(cycle)) {
        pia.processEvent();
    }

    if (isDue<SLOT_SEC>(cycle)) {

        //
        // Check secondary slots
        //

        if (isDue<SLOT_TER>(cycle)) {

            //
            // Check tertiary slots
            //
            if (isDue<SLOT_RSH>(cycle)) {
                retroShell.serviceEvent();
            }
            if (isDue<SLOT_SWI>(cycle)) {
                processSWIEvent(eventid[SLOT_SWI]);
            }
            if (isDue<SLOT_SRV>(cycle)) {
                remoteManager.serviceServerEvent();
            }
            if (isDue<SLOT_BTR>(cycle)) {
                logicAnalyzer.beamtraps.processEvent();
            }
            if (isDue<SLOT_INS>(cycle)) {
                processINSEvent();
            }

            // Determine the next trigger cycle for all tertiary slots
            Cycle next = trigger[SLOT_TER + 1];
            for (isize i = SLOT_TER + 2; i < SLOT_COUNT; i++) {
                if (trigger[i] < next) next = trigger[i];
            }
            rescheduleAbs<SLOT_TER>(next);
        }

        // Determine the next trigger cycle for all secondary slots
        Cycle next = trigger[SLOT_SEC + 1];
        for (isize i = SLOT_SEC + 2; i <= SLOT_TER; i++) {
            if (trigger[i] < next) next = trigger[i];
        }
        rescheduleAbs<SLOT_SEC>(next);
    }

    // Determine the next trigger cycle for all primary slots
    Cycle next = trigger[0];
    for (isize i = 1; i <= SLOT_SEC; i++) {
        if (trigger[i] < next) next = trigger[i];
    }
    nextTrigger = next;
}

void
Atari::processINSEvent()
{
    u64 mask = data[SLOT_INS];

    // Analyze bit mask
    if (mask & 1LL << long(Class::Atari))           { record(); }
    if (mask & 1LL << long(Class::CPU))             { cpu.record(); }
    if (mask & 1LL << long(Class::Memory))          { mem.record(); }
    if (mask & 1LL << long(Class::PIA))             { pia.record(); }
    if (mask & 1LL << long(Class::TIA))             { tia.record(); }

    // Reschedule the event
    rescheduleRel<SLOT_INS>(Cycle(inspectionInterval * PAL::CPU_CYCLES_PER_SEC));
}

void
Atari::setFlag(u32 flag)
{
    SYNCHRONIZED

    flags |= flag;
}

void
Atari::clearFlag(u32 flag)
{
    SYNCHRONIZED

    flags &= ~flag;
}

std::unique_ptr<Snapshot>
Atari::takeSnapshot(utl::Compressor compressor)
{
    std::unique_ptr<Snapshot> result;

    // Take the snapshot
    { SUSPENDED result = std::make_unique<Snapshot>(*this); }

    // Compress the snapshot if requested
    result->compress(compressor);

    return result;
}

void
Atari::loadSnapshot(const MediaFile &file)
{
    try {

        const Snapshot &snap = dynamic_cast<const Snapshot &>(file);

        // Make a copy so we can modify the snapshot
        Snapshot snapshot(snap);

        // Uncompress the snapshot
        snapshot.uncompress();

        try {

            // Restore the saved state
            loadState(snapshot.getSnapshotData());

            // Print some debug info if requested
            if CONSTEXPR (LOG_SNP != LOG_OFF) dump(Category::State);

        } catch (Error &error) {

            /* If we reach this point, the emulator has been put into an
             * inconsistent state due to corrupted snapshot data. We cannot
             * continue emulation, because it would likely crash the
             * application. Because we cannot revert to the old state either,
             * we perform a hard reset to eliminate the inconsistency.
             */
            hardReset();
            throw error;
        }

        // Inform the GUI
        // msgQueue.put(vic.pal() ? MSG_PAL : MSG_NTSC);
        msgQueue.put(Msg::SNAPSHOT_RESTORED);

    } catch (...) {

        throw IOError(IOError::FILE_TYPE_MISMATCH);
    }
}

void
Atari::processSWIEvent(EventID id)
{
    switch (id) {

        case SWI_ON:    setSlider(Slider(data[SLOT_SWI]), true); break;
        case SWI_OFF:   setSlider(Slider(data[SLOT_SWI]), false); break;

        default:
            fatalError;
    }
    
    cancel<SLOT_SWI>();
}

/*
void
Atari::attachCartridge(const fs::path &path, bool reset)
{
    CartFile file(path);
    attachCartridge(file, reset);
}

void
Atari::attachCartridge(const MediaFile &file, bool reset)
{
    SUSPENDED

    try {

        const auto &romFile = dynamic_cast<const CartFile &>(file);
        auto newCartridge = Cartridge::makeWithFile(*this, romFile);
        cart = std::move(newCartridge);

        if (reset) hardReset();

    } catch (...) {

        throw IOError(IOError::FILE_TYPE_MISMATCH);
    }
}

void
Atari::detachCartridge()
{
    SUSPENDED

    cart = std::make_unique<Cartridge>(*this);
}

void
Atari::setCartType(CartType newType)
{
    logmsg(LOG_CRT, "Setting cartridge type to %s\n", CartTypeEnum::key(newType));

    if (cart->traits.cartType != newType) {

        SUSPENDED

        // Create a new cartridge of the proper subclass
        auto newCart = Cartridge::makeWithType(*this, newType);

        // Preserve information from the existing cartridge
        newCart->traits = cart->traits;
        newCart->predictedCartType = cart->predictedCartType;

        // Set the new type
        newCart->traits.cartType = newType;

        // Replace the existing cartridge
        cart = std::move(newCart);

        printf("New cart type assigned\n");
    }
}

void
Atari::revertCartType()
{
    setCartType(cart->predictedCartType);
}
*/

void
Atari::loadRom(const fs::path &path)
{
    CartFile file(path);
    loadRom(file);
}

void
Atari::loadRom(const MediaFile &file)
{

}

u32
Atari::random()
{
    return random(u32(cpu.clock));
}

u32
Atari::random(u32 seed)
{
    // Parameters for the Linear Congruential Generator (LCG)
    u64 a = 1664525;
    u64 c = 1013904223;
    u64 m = 1LL << 32;

    // Apply the LCG formula
    return u32((a * seed + c) % m);
}

}
