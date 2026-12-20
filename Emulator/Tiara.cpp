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
#include "Tiara.h"
#include "Emulator.h"
#include "utl/abilities/Dumpable.h"

namespace tiara {

DefaultsAPI Tiara::defaults(&Emulator::defaults);

void 
API::suspend()
{
    emu->suspend();
}

void 
API::resume()
{
    emu->resume();
}

bool 
API::isUserThread() const
{
    return !emu->isEmulatorThread();
}

string
Tiara::version()
{
    return Atari::version();
}

string
Tiara::build()
{
    return Atari::build();
}

string
Tiara::snapshotVersion()
{
    return Atari::snapshotVersion();
}

Tiara::Tiara() {

    emu = new Emulator();

    atari.emu = emu;
    atari.atari = &emu->main;

    mem.emu = emu;
    mem.mem = &emu->main.mem;
    mem.debugger.emu = emu;
    mem.debugger.mem = &emu->main.mem;

    cpu.emu = emu;
    cpu.cpu = &emu->main.cpu;
    cpu.debugger.emu = emu;
    cpu.debugger.cpu = &emu->main.cpu;
    cpu.breakpoints.emu = emu;
    cpu.breakpoints.guards = &emu->main.cpu.breakpoints;
    cpu.watchpoints.emu = emu;
    cpu.watchpoints.guards = &emu->main.cpu.watchpoints;

    pia.emu = emu;
    pia.pia = &emu->main.pia;

    tia.emu = emu;
    tia.tia = &emu->main.tia;

    audioPort.emu = emu;
    audioPort.audioPort = &emu->main.audioPort;

    videoPort.emu = emu;
    videoPort.videoPort = &emu->main.videoPort;

    xray.emu = emu;
    xray.xray = &emu->main.tia.xray;

    logicAnalyzer.emu = emu;
    logicAnalyzer.logicAnalyzer = &emu->main.logicAnalyzer;
    logicAnalyzer.beamtraps.emu = emu;
    logicAnalyzer.beamtraps.guards = &emu->main.logicAnalyzer.beamtraps;

    controlPort1.emu = emu;
    controlPort1.controlPort = &emu->main.port1;
    controlPort1.joystick.emu = emu;
    controlPort1.joystick.joystick = &emu->main.port1.joystick;
    controlPort1.paddle.emu = emu;
    controlPort1.paddle.paddle = &emu->main.port1.paddle;

    controlPort2.emu = emu;
    controlPort2.controlPort = &emu->main.port2;
    controlPort2.joystick.emu = emu;
    controlPort2.joystick.joystick = &emu->main.port2.joystick;
    controlPort2.paddle.emu = emu;
    controlPort2.paddle.paddle = &emu->main.port2.paddle;

    cartPort.emu = emu;
    cartPort.cartPort = &emu->main.cartPort;

    remoteManager.emu = emu;
    remoteManager.remoteManager = &emu->main.remoteManager;

    retroShell.emu = emu;
    retroShell.retroShell = &emu->main.retroShell;

    defaults.emu = emu;
    defaults.defaults = &emu->defaults;
}

Tiara::~Tiara()
{
    // A suspended emulator thread cannot be halted, so give up forgotten suspensions
    while (emu->isSuspendedByCurrentThread()) emu->resume();

    halt();

    delete emu;
    emu = nullptr;
}

const EmulatorInfo &
Tiara::getInfo() const 
{
    return emu->getInfo();
}

const EmulatorInfo &
Tiara::getCachedInfo() const
{
    return emu->getCachedInfo();
}

const EmulatorMetrics &
Tiara::getMetrics() const 
{
    return emu->getMetrics();
}

bool
Tiara::isPoweredOn() const
{
    return emu->isPoweredOn();
}

bool
Tiara::isPoweredOff() const
{
    return emu->isPoweredOff();
}

bool
Tiara::isPaused() const
{
    return emu->isPaused();
}

bool
Tiara::isRunning() const
{
    return emu->isRunning();
}

bool
Tiara::isSuspended() const
{
    return emu->isSuspended();
}

bool
Tiara::isHalted() const
{
    return emu->isHalted();
}

bool
Tiara::isWarping() const
{
    return emu->isWarping();
}

bool
Tiara::isTracking() const
{
    return emu->isTracking();
}

void 
Tiara::checkReady() const
{
    return emu->checkReady();
}

void
Tiara::powerOn()
{
    emu->sendAndWait(Command(Cmd::POWER_ON));
}

void
Tiara::powerOnAsync()
{
    emu->put(Command(Cmd::POWER_ON));
}

void
Tiara::powerOff()
{
    emu->sendAndWait(Command(Cmd::POWER_OFF));
}

void
Tiara::powerOffAsync()
{
    emu->put(Command(Cmd::POWER_OFF));
}

void
Tiara::run()
{
    // Throw an exception if the emulator is not ready to run
    checkReady();

    emu->sendAndWait(Command(Cmd::RUN));
}

void
Tiara::runAsync()
{
    // Throw an exception if the emulator is not ready to run
    checkReady();

    emu->put(Command(Cmd::RUN));
}

void
Tiara::pause()
{
    emu->sendAndWait(Command(Cmd::PAUSE));
}

void
Tiara::pauseAsync()
{
    emu->put(Command(Cmd::PAUSE));
}

void 
Tiara::halt()
{
    // Nothing to do without a running emulator thread
    if (!emu->isLaunched()) return;

    // A suspended thread cannot process the halt command, so waiting for it would never end
    if (emu->isSuspendedByCurrentThread()) throw CoreError(CoreError::NOT_LAUNCHED, "The emulator thread is suspended by the calling thread.");

    emu->put(Cmd::HALT);
    emu->join();
}

void
Tiara::hardReset()
{
    emu->sendAndWait(Command(Cmd::HARD_RESET));
}

void
Tiara::hardResetAsync()
{
    emu->put(Command(Cmd::HARD_RESET));
}

void
Tiara::softReset()
{
    emu->sendAndWait(Command(Cmd::SOFT_RESET));
}

void
Tiara::softResetAsync()
{
    emu->put(Command(Cmd::SOFT_RESET));
}

void
Tiara::warpOn(isize source)
{
    if (source < 0 || source > 6) throw CoreError(CoreError::OPT_INV_ARG, "0...6");
    emu->sendAndWait(Command(Cmd::WARP_ON, source));
}

void
Tiara::warpOnAsync(isize source)
{
    emu->put(Command(Cmd::WARP_ON, source));
}

void
Tiara::warpOff(isize source)
{
    if (source < 0 || source > 6) throw CoreError(CoreError::OPT_INV_ARG, "0...6");
    emu->sendAndWait(Command(Cmd::WARP_OFF, source));
}

void
Tiara::warpOffAsync(isize source)
{
    emu->put(Command(Cmd::WARP_OFF, source));
}

void
Tiara::trackOn(isize source)
{
    if (source < 0 || source > 6) throw CoreError(CoreError::OPT_INV_ARG, "0...6");
    emu->sendAndWait(Command(Cmd::TRACK_ON, source));
}

void
Tiara::trackOnAsync(isize source)
{
    emu->put(Command(Cmd::TRACK_ON, source));
}

void
Tiara::trackOff(isize source)
{
    if (source < 0 || source > 6) throw CoreError(CoreError::OPT_INV_ARG, "0...6");
    emu->sendAndWait(Command(Cmd::TRACK_OFF, source));
}

void
Tiara::trackOffAsync(isize source)
{
    emu->put(Command(Cmd::TRACK_OFF, source));
}

void
Tiara::stepCycle()
{
    emu->sendAndWait(Command(Cmd::STEP_CYCLE));
}

void
Tiara::stepCycleAsync()
{
    emu->put(Command(Cmd::STEP_CYCLE));
}

void
Tiara::stepInto()
{
    emu->sendAndWait(Command(Cmd::STEP_INTO));
}

void
Tiara::stepIntoAsync()
{
    emu->put(Command(Cmd::STEP_INTO));
}

void
Tiara::stepOver()
{
    emu->sendAndWait(Command(Cmd::STEP_OVER));
}

void
Tiara::stepOverAsync()
{
    emu->put(Command(Cmd::STEP_OVER));
}

void
Tiara::finishLine()
{
    emu->sendAndWait(Command(Cmd::FINISH_LINE));
}

void
Tiara::finishLineAsync()
{
    emu->put(Command(Cmd::FINISH_LINE));
}

void
Tiara::finishFrame()
{
    emu->sendAndWait(Command(Cmd::FINISH_FRAME));
}

void
Tiara::finishFrameAsync()
{
    emu->put(Command(Cmd::FINISH_FRAME));
}

void
Tiara::wakeUp()
{
    emu->wakeUp();
}

void
Tiara::launch(const void *listener, Callback *func)
{
    emu->launch(listener, func);
}

void
Tiara::removeListener()
{
    emu->main.msgQueue.setListener(nullptr, nullptr);
}

bool
Tiara::isLaunched() const
{
    return emu->isLaunched();
}

i64
Tiara::get(Opt option) const
{
    return emu->get(option);
}

i64
Tiara::get(Opt option, isize id) const
{
    return emu->get(option, id);
}

void
Tiara::set(Opt opt, i64 value)
{
    emu->sendAndWait(Command(Cmd::CONFIG_ALL, ConfigCmd { .option = opt, .value = value }));
}

void
Tiara::setAsync(Opt opt, i64 value)
{
    emu->put(Command(Cmd::CONFIG_ALL, ConfigCmd { .option = opt, .value = value }));
}

void
Tiara::set(Opt opt, i64 value, isize id)
{
    emu->sendAndWait(Command(Cmd::CONFIG, ConfigCmd { .option = opt, .value = value, .id = id }));
}

void
Tiara::setAsync(Opt opt, i64 value, isize id)
{
    emu->put(Command(Cmd::CONFIG, ConfigCmd { .option = opt, .value = value, .id = id }));
}

void
Tiara::check(Opt opt, i64 value)
{
    emu->check(opt, value);
}

void
Tiara::check(Opt opt, i64 value, isize id)
{
    emu->check(opt, value, { id });
}

void
Tiara::exportConfig(const fs::path &path, bool diff) const
{
    emu->main.exportConfig(path, diff);
}

void
Tiara::exportConfig(std::ostream &stream, bool diff) const
{
    emu->main.exportConfig(stream, diff);
}

void
Tiara::call(const std::function<void()> &fn)
{
    emu->call(fn);
}

void
Tiara::callAsync(std::function<void()> fn, std::function<void(std::exception_ptr)> done)
{
    emu->callAsync(std::move(fn), std::move(done));
}

void
Tiara::put(const Command &cmd)
{
    emu->sendAndWait(cmd);
}

void
Tiara::putAsync(const Command &cmd)
{
    emu->put(cmd);
}


//
// C64
//

u64
AtariAPI::getAutoInspectionMask() const
{
    return atari->getAutoInspectionMask();
}

void
AtariAPI::setAutoInspectionMask(u64 mask)
{
    atari->setAutoInspectionMask(mask);
}

const AtariInfo &
AtariAPI::getInfo() const
{
    return atari->getInfo();
}

const AtariInfo &
AtariAPI::getCachedInfo() const
{
    return atari->getCachedInfo();
}

std::unique_ptr<Snapshot>
AtariAPI::takeSnapshot(utl::Compressor compressor)
{
    return atari->takeSnapshot(compressor);
}

void
AtariAPI::loadSnapshot(const Snapshot &snapshot)
{
    emu->call([&]{ atari->loadSnapshot(snapshot); });
}

void
AtariAPI::loadSnapshot(const std::filesystem::path &path)
{
    emu->call([&]{ atari->loadSnapshot(Snapshot(path)); });
}

void
AtariAPI::loadSnapshotAsync(const std::filesystem::path &path)
{
    emu->callAsync([this, path]{ atari->loadSnapshot(Snapshot(path)); });
}

void
AtariAPI::saveSnapshot(const std::filesystem::path &path, utl::Compressor compressor) const
{
    atari->takeSnapshot(compressor)->writeToFile(path);
}


//
// Components (Cartridge port)
//

CartTraits
CartPortAPI::getCartridgeTraits() const
{
    return cartPort->traits;
}

void
CartPortAPI::attachCartridge(const std::filesystem::path &path, bool reset)
{
    emu->call([&]{ cartPort->attachCartridge(path, reset); });
}

void
CartPortAPI::attachCartridgeAsync(const std::filesystem::path &path, bool reset)
{
    emu->callAsync([this, path, reset]{ cartPort->attachCartridge(path, reset); });
}

void
CartPortAPI::attachCartridge(const MediaFile &file, bool reset)
{
    emu->call([&]{ cartPort->attachCartridge(file, reset); });
}

void
CartPortAPI::attachTestCartridge(bool reset)
{
    emu->call([&]{ cartPort->attachTestCartridge(reset); });
}

void
CartPortAPI::detachCartridge()
{
    emu->call([&]{ cartPort->detachCartridge(); });
}

void
CartPortAPI::revertCartType()
{
    emu->call([&]{ cartPort->revertCartType(); });
}


//
// Components (Guards)
//

isize
GuardsAPI::elements() const
{
    return guards->elements();
}

std::optional<GuardInfo>
GuardsAPI::guardNr(isize nr) const
{
    return guards->guardNr(nr);
}

std::optional<GuardInfo>
GuardsAPI::guardAt(u32 target) const
{
    return guards->guardAt(target);
}

void
GuardsAPI::setAt(u32 target, isize ignores)
{
    emu->call([&]{ guards->setAt(target, ignores); });
}

void
GuardsAPI::setAtAsync(u32 target, isize ignores)
{
    emu->callAsync([this, target, ignores]{ guards->setAt(target, ignores); });
}

void
GuardsAPI::moveTo(isize nr, u32 newTarget)
{
    emu->call([&]{ guards->moveTo(nr, newTarget); });
}

void
GuardsAPI::moveToAsync(isize nr, u32 newTarget)
{
    emu->callAsync([this, nr, newTarget]{ guards->moveTo(nr, newTarget); });
}

void
GuardsAPI::remove(isize nr)
{
    emu->call([&]{ guards->remove(nr); });
}

void
GuardsAPI::removeAsync(isize nr)
{
    emu->callAsync([this, nr]{ guards->remove(nr); });
}

void
GuardsAPI::removeAt(u32 target)
{
    emu->call([&]{ guards->removeAt(target); });
}

void
GuardsAPI::removeAtAsync(u32 target)
{
    emu->callAsync([this, target]{ guards->removeAt(target); });
}

void
GuardsAPI::removeAll()
{
    emu->call([&]{ guards->removeAll(); });
}

void
GuardsAPI::removeAllAsync()
{
    emu->callAsync([this]{ guards->removeAll(); });
}

void
GuardsAPI::enable(isize nr)
{
    emu->call([&]{ guards->enable(nr); });
}

void
GuardsAPI::enableAsync(isize nr)
{
    emu->callAsync([this, nr]{ guards->enable(nr); });
}

void
GuardsAPI::enableAt(u32 target)
{
    emu->call([&]{ guards->enableAt(target); });
}

void
GuardsAPI::enableAtAsync(u32 target)
{
    emu->callAsync([this, target]{ guards->enableAt(target); });
}

void
GuardsAPI::enableAll()
{
    emu->call([&]{ guards->enableAll(); });
}

void
GuardsAPI::enableAllAsync()
{
    emu->callAsync([this]{ guards->enableAll(); });
}

void
GuardsAPI::disable(isize nr)
{
    emu->call([&]{ guards->disable(nr); });
}

void
GuardsAPI::disableAsync(isize nr)
{
    emu->callAsync([this, nr]{ guards->disable(nr); });
}

void
GuardsAPI::disableAt(u32 target)
{
    emu->call([&]{ guards->disableAt(target); });
}

void
GuardsAPI::disableAtAsync(u32 target)
{
    emu->callAsync([this, target]{ guards->disableAt(target); });
}

void
GuardsAPI::disableAll()
{
    emu->call([&]{ guards->disableAll(); });
}

void
GuardsAPI::disableAllAsync()
{
    emu->callAsync([this]{ guards->disableAll(); });
}

void
GuardsAPI::toggle(isize nr)
{
    emu->call([&]{ guards->toggle(nr); });
}

void
GuardsAPI::toggleAsync(isize nr)
{
    emu->callAsync([this, nr]{ guards->toggle(nr); });
}


//
// CPU
//

const CPUInfo &
CPUAPI::getInfo() const
{
    return cpu->getInfo();
}

const CPUInfo &
CPUAPI::getCachedInfo() const
{
    return cpu->getCachedInfo();
}



//
// CPU debugger
//

namespace {

void
checkDisassemblyFormat(const string &fmt)
{
    for (usize i = 0; i < fmt.size(); i++) {

        if (fmt[i] != '%') continue;

        while (++i < fmt.size() && isdigit(fmt[i])) { }

        if (i >= fmt.size()) throw CoreError(CoreError::OPT_INV_ARG, "A directive after %");
        if (!strchr("lpaxysbif", fmt[i])) throw CoreError(CoreError::OPT_INV_ARG, "l, p, a, x, y, s, b, i, or f after %");
    }
}

}

isize
CPUDebuggerAPI::loggedInstructions() const
{
    return cpu->debugger.loggedInstructions();
}

void
CPUDebuggerAPI::clearLog()
{
    cpu->debugger.clearLog();
}

RecordedInstruction
CPUDebuggerAPI::logEntry(isize nr) const
{
    return cpu->debugger.logEntryAbs(nr);
}

void
CPUDebuggerAPI::setNumberFormat(DasmNumberFormat instrFormat, DasmNumberFormat dataFormat)
{
    auto style = cpu->getDasmStyle();
    style.instr = instrFormat;
    style.data = dataFormat;
    cpu->setDasmStyle(style);
}

string
CPUDebuggerAPI::disassemble(u16 addr, const string &fmt, isize *len) const
{
    checkDisassemblyFormat(fmt);

    int length = 0;
    auto result = cpu->disassemble(fmt, addr, &length);
    if (len) *len = length;

    return result;
}

string
CPUDebuggerAPI::disassemble(u16 addr, const string &fmt, const DasmStyle &style, isize *len) const
{
    checkDisassemblyFormat(fmt);

    int length = 0;
    auto result = cpu->disassemble(fmt, addr, style, &length);
    if (len) *len = length;

    return result;
}

string
CPUDebuggerAPI::disassembleRecorded(isize nr, const string &fmt, isize *len) const
{
    checkDisassemblyFormat(fmt);

    int length = 0;
    auto result = cpu->debugger.disassembleRecorded(fmt, nr, &length);
    if (len) *len = length;

    return result;
}

string
CPUDebuggerAPI::disassembleRecorded(isize nr, const string &fmt, const DasmStyle &style, isize *len) const
{
    checkDisassemblyFormat(fmt);

    int length = 0;
    auto result = cpu->debugger.disassembleRecorded(fmt, nr, style, &length);
    if (len) *len = length;

    return result;
}


//
// Memory debugger
//

namespace {

utl::Dumpable::DataProvider
provider(const Memory &mem, u16 addr, isize bytes, MemType src)
{
    return [&mem, addr, bytes, src](isize offset, isize n) -> std::optional<isize> {

        isize value = 0;

        while (n-- > 0) {

            if (offset >= bytes) return {};
            value = value << 8 | mem.spy(u16(addr + offset++), src);
        }
        return value;
    };
}

string
numberDump(const Memory &mem, MemType src, u16 addr, isize bytes, isize sz, isize base)
{
    isize group = (sz == 2 || sz == 4) ? sz : 1;
    string unit = group == 4 ? "%l " : group == 2 ? "%w " : "%b ";

    // Unmapped memory is shown as '--', no matter which number system is used
    if (src == MemType::NONE) unit = string(2 * group, '-') + " ";

    string fmt;
    for (isize i = 0; i < bytes / group; i++) fmt += unit;
    if (src == MemType::NONE) return fmt;

    std::stringstream ss;
    utl::Dumpable::dump(ss, { .base = base, .uppercase = true, .pad = '0' }, fmt, provider(mem, addr, bytes, src));
    return ss.str();
}

}

string
MemoryDebuggerAPI::ascDump(MemType src, u16 addr, isize bytes) const
{
    // Unmapped memory has no text representation
    if (src == MemType::NONE) return "";

    string fmt;
    for (isize i = 0; i < bytes; i++) fmt += "%c";

    // Only a part of the character set is shown as it is
    auto printable = [](int c) { return (c >= 32 && c <= 57) || (c >= 65 && c <= 90); };

    std::stringstream ss;
    utl::Dumpable::dump(ss, { .base = 16, .printable = printable }, fmt, provider(*mem, addr, bytes, src));
    return ss.str();
}

string
MemoryDebuggerAPI::hexDump(MemType src, u16 addr, isize bytes, isize sz) const
{
    return numberDump(*mem, src, addr, bytes, sz, 16);
}

string
MemoryDebuggerAPI::decDump(MemType src, u16 addr, isize bytes, isize sz) const
{
    return numberDump(*mem, src, addr, bytes, sz, 10);
}

string
MemoryDebuggerAPI::memDump(MemType src, u16 addr, isize bytes, isize sz) const
{
    return hexDump(src, addr, bytes, sz) + "  " + ascDump(src, addr, bytes);
}

//
// Memory
//

const MemConfig &
MemoryAPI::getConfig() const
{
    return mem->getConfig();
}

const MemInfo &
MemoryAPI::getInfo() const
{
    return mem->getInfo();
}

const MemInfo &
MemoryAPI::getCachedInfo() const
{
    return mem->getCachedInfo();
}

u8
MemoryAPI::peek(u16 addr) const
{
    return mem->spy(addr);
}

void
MemoryAPI::poke(u16 addr, u8 val)
{
    mem->poke(addr, val);
}

void
MemoryAPI::drawHeatmap(u32 *buffer, isize width, isize height) const
{
    return mem->heatmap.draw(buffer, width, height);
}


//
// PIA
//

const PIAConfig &
PIAAPI::getConfig() const
{
    return pia->getConfig();
}

const PIAInfo &
PIAAPI::getInfo() const
{
    return pia->getInfo();
}

const PIAInfo &
PIAAPI::getCachedInfo() const
{
    return pia->getCachedInfo();
}

const PIAMetrics &
PIAAPI::getMetrics() const
{
    return pia->getMetrics();
}

const PIAMetrics &
PIAAPI::getCachedMetrics() const
{
    return pia->getCachedMetrics();
}


//
// TIA
//

const TIATraits &
TIAAPI::getTraits() const
{
    return tia->getTraits();
}

const TIAConfig &
TIAAPI::getConfig() const
{
    return tia->getConfig();
}

const TIAInfo &
TIAAPI::getInfo() const
{
    return tia->getInfo();
}

const TIAInfo &
TIAAPI::getCachedInfo() const
{
    return tia->getCachedInfo();
}

const TIAMetrics &
TIAAPI::getMetrics() const
{
    return tia->getMetrics();
}

const TIAMetrics &
TIAAPI::getCachedMetrics() const
{
    return tia->getCachedMetrics();
}

u32
TIAAPI::getColor(isize nr) const
{
    return tia->monitor.getColor(nr);
}

u32
TIAAPI::getColor(isize nr, Palette palette) const
{
    return 0; // tia->getColor(nr, palette);
}

/*
void
TIAAPI::setColor(TIARegister reg, u8 r, u8 g, u8 b)
{
    tia->setColor(reg, r, g, b);
}
*/

void
TIAAPI::lockReg(TIARegister reg)
{
    emu->set(Opt::TIA_REG_LOCK, emu->get(Opt::TIA_REG_LOCK) | (1LL << long(reg)));
}

void
TIAAPI::unlockReg(TIARegister reg)
{
    emu->set(Opt::TIA_REG_LOCK, emu->get(Opt::TIA_REG_LOCK) & ~(1LL << long(reg)));
}

void
TIAAPI::toggleRegLock(TIARegister reg)
{
    emu->set(Opt::TIA_REG_LOCK, emu->get(Opt::TIA_REG_LOCK) ^ (1LL << long(reg)));
}

void
TIAAPI::watchReg(TIARegister reg)
{
    emu->set(Opt::TIA_REG_WATCH, emu->get(Opt::TIA_REG_WATCH) | (1LL << long(reg)));
}

void
TIAAPI::unwatchReg(TIARegister reg)
{
    emu->set(Opt::TIA_REG_WATCH, emu->get(Opt::TIA_REG_WATCH) & ~(1LL << long(reg)));
}

void
TIAAPI::toggleRegWatch(TIARegister reg)
{
    emu->set(Opt::TIA_REG_WATCH, emu->get(Opt::TIA_REG_WATCH) ^ (1LL << long(reg)));
}

//
// Audio port
//

const AudioPortConfig &
AudioPortAPI::getConfig() const
{
    return audioPort->getConfig();
}

const AudioPortInfo &
AudioPortAPI::getInfo() const
{
    return audioPort->getInfo();
}

const AudioPortInfo &
AudioPortAPI::getCachedInfo() const
{
    return audioPort->getCachedInfo();
}

const AudioPortMetrics &
AudioPortAPI::getMetrics() const
{
    return audioPort->getMetrics();
}

const AudioPortMetrics &
AudioPortAPI::getCachedMetrics() const
{
    return audioPort->getCachedMetrics();
}

isize
AudioPortAPI::copyMono(float *buffer, isize n)
{
    return audioPort->copyMono(buffer, n);
}

isize
AudioPortAPI::copyStereo(float *left, float *right, isize n)
{
    return audioPort->copyStereo(left, right, n);
}

isize
AudioPortAPI::copyInterleaved(float *buffer, isize n)
{
    return audioPort->copyInterleaved(buffer, n);
}

float
AudioPortAPI::draw(u32 *buffer, isize width, isize height,
           float maxAmp, u32 color, isize source) const
{
    if (source == 0) {
        audioPort->stream.drawL(buffer, width, height, color);
    } else {
        audioPort->stream.drawR(buffer, width, height, color);
    }
    return 0;
}

//
// Video port
//

const VideoPortConfig &
VideoPortAPI::getConfig() const
{
    return videoPort->getConfig();
}

const u32 *
VideoPortAPI::getTexture() const
{
    return emu->getTexture();
}

const u32 *
VideoPortAPI::getXrayTexture() const
{
    return emu->getDmaTexture();
}


//
// X-Ray
//

const XRayConfig &
XRayAPI::getConfig() const
{
    return xray->getConfig();
}


//
// Logic Analyzer
//

const LaSignals *
LogicAnalyzerAPI::getData(isize line) const
{
    return logicAnalyzer->getData(line);
}


//
// Joystick
//

const JoystickInfo &
JoystickAPI::getInfo() const
{
    return joystick->getInfo();
}

const JoystickInfo &
JoystickAPI::getCachedInfo() const
{
    return joystick->getCachedInfo();
}

const JoystickConfig &
JoystickAPI::getConfig() const
{
    return joystick->getConfig();
}

void
JoystickAPI::trigger(GamePadAction event)
{
    emu->put(Command(Cmd::JOY_EVENT, GamePadCmd { .port = joystick->objid, .action = event }));
}


//
// Paddle
//

const PaddleInfo &
PaddleAPI::getInfo() const
{
    return paddle->getInfo();
}

const PaddleInfo &
PaddleAPI::getCachedInfo() const
{
    return paddle->getCachedInfo();
}

bool
PaddleAPI::detectShakeXY(double x, double y)
{
    return paddle->detectShakeXY(x, y);
}

bool
PaddleAPI::detectShakeDxDy(double dx, double dy)
{
    return paddle->detectShakeDxDy(dx, dy);
}


//
// RemoteManager
//

const RemoteManagerInfo &
RemoteManagerAPI::getInfo() const
{
    return remoteManager->getInfo();
}

const RemoteManagerInfo &
RemoteManagerAPI::getCachedInfo() const
{
    return remoteManager->getCachedInfo();
}


//
// RetroShell
//

string
RetroShellAPI::text() const
{
    return retroShell->text();
}

isize
RetroShellAPI::cursorRel()
{
    return retroShell->cursorRel();
}

void
RetroShellAPI::press(RSKey key, bool shift)
{
    retroShell->press(key, shift);
}

void
RetroShellAPI::press(char c)
{
    retroShell->press(c);
}

void
RetroShellAPI::press(const string &s)
{
    retroShell->press(s);
}

void
RetroShellAPI::execScript(std::stringstream &ss)
{
    retroShell->asyncExecScript(ss);
}

void
RetroShellAPI::execScript(const std::ifstream &fs)
{
    retroShell->asyncExecScript(fs);
}

void
RetroShellAPI::execScript(const string &contents)
{
    retroShell->asyncExecScript(contents);
}

void 
RetroShellAPI::execScript(const MediaFile &file)
{
    retroShell->asyncExecScript(file);
}

void
RetroShellAPI::setStream(std::ostream &os)
{
    retroShell->setStream(os);
}


//
// Expansion port
//

/*
CartridgeTraits
ExpansionPortAPI::getCartridgeTraits() const
{
    return expansionPort->getCartridgeTraits();
}

const CartridgeInfo &
ExpansionPortAPI::getInfo() const
{
    return expansionPort->getInfo();
}

const CartridgeInfo &
ExpansionPortAPI::getCachedInfo() const
{
    return expansionPort->getCachedInfo();
}
*/


//
// Defaults
//

void
DefaultsAPI::load(const fs::path &path)
{
    defaults->load(path);
}

void
DefaultsAPI::load(std::ifstream &stream)
{
    defaults->load(stream);
}

void
DefaultsAPI::load(std::stringstream &stream)
{
    defaults->load(stream);
}

void
DefaultsAPI::save(const fs::path &path)
{
    defaults->save(path);
}

void
DefaultsAPI::save(std::ofstream &stream)
{
    defaults->save(stream);
}

void
DefaultsAPI::save(std::stringstream &stream)
{
    defaults->save(stream);
}

string
DefaultsAPI::getRaw(const string &key) const
{
    return defaults->getRaw(key);
}

i64
DefaultsAPI::get(const string &key) const
{
    return defaults->get(key);
}

i64
DefaultsAPI::get(Opt option, isize nr) const
{
    return defaults->get(option, nr);
}

string
DefaultsAPI::getFallbackRaw(const string &key) const
{
    return defaults->getFallbackRaw(key);
}

i64
DefaultsAPI::getFallback(const string &key) const
{
    return defaults->getFallback(key);
}

i64
DefaultsAPI::getFallback(Opt option, isize nr) const
{
    return defaults->getFallback(option, nr);
}

void
DefaultsAPI::set(const string &key, const string &value)
{
    defaults->set(key, value);
}

void
DefaultsAPI::set(Opt opt, const string &value)
{
    defaults->set(opt, value);
}

void
DefaultsAPI::set(Opt opt, const string &value, std::vector<isize> objids)
{
    defaults->set(opt, value, objids);
}

void
DefaultsAPI::set(Opt opt, i64 value)
{
    defaults->set(opt, value);
}

void
DefaultsAPI::set(Opt opt, i64 value, std::vector<isize> objids)
{
    defaults->set(opt, value, objids);
}

void
DefaultsAPI::setFallback(const string &key, const string &value)
{
    defaults->setFallback(key, value);
}

void
DefaultsAPI::setFallback(Opt opt, const string &value)
{
    defaults->setFallback(opt, value);
}

void
DefaultsAPI::setFallback(Opt opt, const string &value, std::vector<isize> objids)
{
    defaults->setFallback(opt, value, objids);
}

void
DefaultsAPI::setFallback(Opt opt, i64 value)
{
    defaults->setFallback(opt, value);
}

void
DefaultsAPI::setFallback(Opt opt, i64 value, std::vector<isize> objids)
{
    defaults->setFallback(opt, value, objids);
}

void
DefaultsAPI::remove()
{
    defaults->remove();
}

void
DefaultsAPI::remove(const string &key)
{
    defaults->remove(key);
}

void
DefaultsAPI::remove(Opt option)
{
    defaults->remove(option);
}

void
DefaultsAPI::remove(Opt option, std::vector <isize> objids)
{
    defaults->remove(option, objids);
}


//
// Danger zone: raw access to the components
//

Emulator &
Tiara::getEmulator()
{
    return *emu;
}

Atari &
Tiara::getAtari()
{
    return emu->main;
}

Memory &
Tiara::getMemory()
{
    return emu->main.mem;
}

CPU &
Tiara::getCPU()
{
    return emu->main.cpu;
}

PIA &
Tiara::getPIA()
{
    return emu->main.pia;
}

TIA &
Tiara::getTIA()
{
    return emu->main.tia;
}

AudioPort &
Tiara::getAudioPort()
{
    return emu->main.audioPort;
}

VideoPort &
Tiara::getVideoPort()
{
    return emu->main.videoPort;
}

XRay &
Tiara::getXRay()
{
    return emu->main.tia.xray;
}

LogicAnalyzer &
Tiara::getLogicAnalyzer()
{
    return emu->main.logicAnalyzer;
}

ControlPort &
Tiara::getControlPort(isize nr)
{
    switch (nr) {

        case PORT_1: return emu->main.port1;
        case PORT_2: return emu->main.port2;

        default:
            throw CoreError(CoreError::OPT_INV_ARG, "0, 1");
    }
}

Joystick &
Tiara::getJoystick(isize port)
{
    return getControlPort(port).joystick;
}

Paddle &
Tiara::getPaddle(isize port)
{
    return getControlPort(port).paddle;
}

CartPort &
Tiara::getCartPort()
{
    return emu->main.cartPort;
}

RemoteManager &
Tiara::getRemoteManager()
{
    return emu->main.remoteManager;
}

RetroShell &
Tiara::getRetroShell()
{
    return emu->main.retroShell;
}

Defaults &
Tiara::getDefaults()
{
    return emu->defaults;
}

}
