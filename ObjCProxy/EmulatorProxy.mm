// -----------------------------------------------------------------------------
// This file is part of Tiara2600
//
// Copyright (C) Dirk W. Hoffmann. www.dirkwhoffmann.de
// Licensed under the GNU General Public License v3
//
// See https://www.gnu.org for license information
// -----------------------------------------------------------------------------

#import "tiaraconfig.h"
#import "EmulatorProxy.h"
#import "Tiara.h"
#import "Snapshot.h"
#import "CartDetector.h"
#import "RVMFile.h"
#import "utl/abilities/Hashable.h"
#import "utl/storage/ZipArchive.h"

using namespace tiara;


//
// Message passing
//

// Declared here because the message queue callback below needs it (implemented further down)
@interface ExceptionWrapper ()

- (void)save:(const std::exception &)exception;

@end

/* Sits between the emulator thread and the GUI. It copies what the message
 * queue only lends out, and hands the message over to the main thread.
 */
@interface MessageBridge : NSObject

@property (nonatomic, weak) id<MessageListener> listener;

@end

@implementation MessageBridge

@synthesize listener = _listener;

@end

// Called by the message queue, on the emulator thread
static void forwardMessage(const void *context, Message msg, std::exception_ptr exception)
{
    // The bridge is owned by the emulator proxy, which outlives the emulator
    MessageBridge *bridge = (__bridge MessageBridge *)context;

    /* The string lives in the queue's ring buffer and is recycled after this
     * call, so it is copied here. Swift never sees the pointer.
     */
    NSString *attachment = @"";
    if (msg.str) {
        NSString *text = [NSString stringWithUTF8String:msg.str];
        if (text) attachment = text;
    }
    msg.str = nullptr;

    // The exception is handed over as a wrapper, which stays valid for as long as it is needed
    ExceptionWrapper *wrapper = nil;
    if (exception) {
        wrapper = [ExceptionWrapper new];
        try { std::rethrow_exception(exception); }
        catch (const std::exception &e) { [wrapper save:e]; }
        catch (...) { wrapper.what = @"Unknown error"; }
    }

    // A main queue is first-in, first-out, so messages keep their order
    dispatch_async(dispatch_get_main_queue(), ^{
        [bridge.listener processMessage:msg attachment:attachment exception:wrapper];
    });
}

@interface EmulatorProxy ()
{
    MessageBridge *messageBridge;
}
@end


//
// Constants
//

@implementation Constants

+ (NSInteger)texWidth { return Texture::width; }
+ (NSInteger)texHeight { return Texture::height; }
+ (NSInteger)firstVisiblePixel { return FIRST_VISIBLE_PIXEL; }
+ (NSInteger)visiblePixels { return VISIBLE_PIXELS; }

@end

@implementation EnumNames

+ (NSString *)tiaRegister:(TIARegister)value { return @(TIARegisterEnum::key(value)); }
+ (NSString *)piaRegister:(PIARegister)value { return @(PIARegisterEnum::key(value)); }
+ (NSString *)eventSlot:(EventSlot)value { return @(EventSlotEnum::help(value)); }
+ (NSString *)cartType:(CartType)value { return @(CartTypeEnum::help(value)); }
+ (NSString *)probe:(Probe)value { return @(ProbeEnum::key(value)); }

@end


//
// Exception wrapper
//

@implementation ExceptionWrapper

@synthesize fault;
@synthesize key;
@synthesize what;

- (instancetype)init {

    if (self = [super init]) {

        self.fault = NULL;
        self.key   = @"";
        self.what  = @"";
    }
    return self;
}

- (void)save:(const std::exception &)exception
{
    if (const auto *error = dynamic_cast<const Error *>(&exception)) {

        self.fault = @(error->payload);
        self.key   = @(error->errstr());
        self.what  = @(error->what());

    } else {

        self.fault = @(0);
        self.key   = @("");
        self.what  = @(exception.what());
    }
}

@end


//
// Base proxies
//

@implementation Proxy

- (instancetype) initWith:(void *)ref
{
    if (ref == nil) {
        return nil;
    }
    if (self = [super init]) {
        obj = ref;
    }
    return self;
}

@end

@implementation CoreComponentProxy

@end


//
// Emulator
//

@implementation EmulatorProxy

@synthesize audioPort;
@synthesize atari;
@synthesize cartPort;
@synthesize beamtraps;
@synthesize pia;
@synthesize cpu;
@synthesize logicAnalyzer;
@synthesize mem;
@synthesize port1;
@synthesize port2;
@synthesize remoteManager;
@synthesize retroShell;
@synthesize tia;
@synthesize videoPort;
@synthesize xray;

- (instancetype) init
{
    if (!(self = [super init])) return self;
    
    // Create the emulator instance
    Tiara *emu = new Tiara();
    obj = emu;

    // Create sub proxys
    audioPort = [[AudioPortProxy alloc] initWith:&emu->audioPort];
    atari = [[AtariProxy alloc] initWith:&emu->atari];
    cartPort = [[CartPortProxy alloc] initWith:&emu->cartPort];
    pia = [[PIAProxy alloc] initWith:&emu->pia];
    cpu = [[CPUProxy alloc] initWith:&emu->cpu];
    logicAnalyzer = [[LogicAnalyzerProxy alloc] initWith:&emu->logicAnalyzer];
    beamtraps = [[GuardsProxy alloc] initWith:&emu->logicAnalyzer.beamtraps];
    mem = [[MemoryProxy alloc] initWith:&emu->mem];
    port1 = [[ControlPortProxy alloc] initWith:&emu->controlPort1];
    port2 = [[ControlPortProxy alloc] initWith:&emu->controlPort2];
    remoteManager = [[RemoteManagerProxy alloc] initWith:&emu->remoteManager];
    retroShell = [[RetroShellProxy alloc] initWith:&emu->retroShell];
    tia = [[TIAProxy alloc] initWith:&emu->tia];
    videoPort = [[VideoPortProxy alloc] initWith:&emu->videoPort];
    xray = [[XRayProxy alloc] initWith:&emu->xray];

    return self;
}

- (Tiara *)emu
{
    return (Tiara *)obj;
}

+ (DefaultsProxy *) defaults
{
    return [[DefaultsProxy alloc] initWith:(void *)&Tiara::defaults];
}

- (void)dealloc
{

}

- (void)kill
{
    assert([self emu] != NULL);
    delete [self emu];
    obj = NULL;
}

+ (NSString *)build
{
    return @(Tiara::build().c_str());
}

+ (NSString *)version
{
    return @(Tiara::version().c_str());
}

- (BOOL)releaseBuild
{
    return releaseBuild;
}

- (BOOL)trackMode
{
    return [self emu]->isTracking();
}

- (void)launch:(ExceptionWrapper *)ex
{
    try { [self emu]->launch(nullptr, nullptr); }
    catch (std::exception &stdex) { [ex save:stdex]; }
}

- (void)launch:(id<MessageListener>)listener exception:(ExceptionWrapper *)ex
{
    messageBridge = [MessageBridge new];
    messageBridge.listener = listener;

    try { [self emu]->launch((__bridge const void *)messageBridge, forwardMessage); }
    catch (std::exception &stdex) { [ex save:stdex]; }
}

- (void)checkReady:(ExceptionWrapper *)ex
{
    try { [self emu]->checkReady(); }
    catch (tiara::Error &error) { [ex save:error]; }
}

- (void)powerOnAsync:(ExceptionWrapper *)ex
{
    try { [self emu]->powerOnAsync(); }
    catch (tiara::Error &error) { [ex save:error]; }
}

- (void)powerOffAsync
{
    [self emu]->powerOffAsync();
}

- (EmulatorInfo)info
{
    return [self emu]->getInfo();
}

- (EmulatorInfo)cachedInfo
{
    return [self emu]->getCachedInfo();
}

- (EmulatorMetrics)stats
{
    return [self emu]->getMetrics();
}

- (BOOL)poweredOn
{
    return [self emu]->isPoweredOn();
}

- (BOOL)poweredOff
{
    return [self emu]->isPoweredOff();
}

- (BOOL)paused
{
    return [self emu]->isPaused();
}

- (BOOL)running
{
    return [self emu]->isRunning();
}

- (BOOL)suspended
{
    return [self emu]->isSuspended();
}

- (BOOL)halted
{
    return [self emu]->isHalted();
}

- (BOOL)warping
{
    return [self emu]->isWarping();
}

- (BOOL)tracking
{
    return [self emu]->isTracking();
}

- (void)runAsync:(ExceptionWrapper *)ex
{
    try { [self emu]->runAsync(); }
    catch (tiara::Error &error) { [ex save:error]; }
}

- (void)pauseAsync
{
    [self emu]->pauseAsync();
}

- (void)halt
{
    [self emu]->halt();
}

- (void)hardResetAsync
{
    [self emu]->hardResetAsync();
}

- (void)softResetAsync
{
    [self emu]->softResetAsync();
}

- (void)suspend
{
    [self emu]->suspend();
}

- (void)resume
{
    [self emu]->resume();
}

- (void)warpOnAsync
{
    [self emu]->warpOnAsync();
}

- (void)warpOnAsync:(NSInteger)source
{
    [self emu]->warpOnAsync(source);
}

- (void)warpOffAsync
{
    [self emu]->warpOffAsync();
}

- (void)warpOffAsync:(NSInteger)source
{
    [self emu]->warpOffAsync(source);
}

- (void)trackOnAsync
{
    [self emu]->trackOnAsync();
}

- (void)trackOnAsync:(NSInteger)source
{
    [self emu]->trackOnAsync(source);
}

- (void)trackOffAsync
{
    [self emu]->trackOffAsync();
}

- (void)trackOffAsync:(NSInteger)source
{
    [self emu]->trackOffAsync(source);
}

- (NSInteger)get:(Opt)opt
{
    return [self emu]->get(opt);
}

- (NSInteger)get:(Opt)opt id:(NSInteger)id
{
    return [self emu]->get(opt, id);
}

- (NSInteger)get:(Opt)opt drive:(NSInteger)id
{
    return [self emu]->get(opt, (long)id);
}

- (BOOL)setAsync:(Opt)opt value:(NSInteger)val
{
    try {
        [self emu]->check(opt, val);
        [self emu]->setAsync(opt, val);
        return true;
    } catch (tiara::Error &exception) {
        return false;
    }
}

- (BOOL)setAsync:(Opt)opt enable:(BOOL)val
{
    try {
        [self emu]->check(opt, val ? 1 : 0);
        [self emu]->setAsync(opt, val ? 1 : 0);
        return true;
    } catch (tiara::Error &exception) {
        return false;
    }
}

- (BOOL)setAsync:(Opt)opt id:(NSInteger)id value:(NSInteger)val
{
    try {
        [self emu]->check(opt, val, id);
        [self emu]->setAsync(opt, val, id);
        return true;
    } catch (tiara::Error &exception) {
        return false;
    }
}

- (BOOL)setAsync:(Opt)opt id:(NSInteger)id enable:(BOOL)val
{
    try {
        [self emu]->check(opt, val ? 1 : 0, id);
        [self emu]->setAsync(opt, val ? 1 : 0, id);
        return true;
    } catch (tiara::Error &exception) {
        return false;
    }
}

- (BOOL)setAsync:(Opt)opt drive:(NSInteger)id value:(NSInteger)val
{
    try {
        [self emu]->check(opt, val, (long)id);
        [self emu]->setAsync(opt, val, (long)id);
        return true;
    } catch (tiara::Error &exception) {
        return false;
    }
}

- (BOOL)setAsync:(Opt)opt drive:(NSInteger)id enable:(BOOL)val
{
    try {
        [self emu]->check(opt, val ? 1 : 0, (long)id);
        [self emu]->setAsync(opt, val ? 1 : 0, (long)id);
        return true;
    } catch (tiara::Error &exception) {
        return false;
    }
}

- (void)exportConfig:(NSURL *)url exception:(ExceptionWrapper *)ex
{
    try { [self emu]->exportConfig([url fileSystemRepresentation]); }
    catch (tiara::Error &error) { [ex save:error]; }
}

- (void)wakeUp
{
    [self emu]->wakeUp();
}

- (void)stepCycle
{
    try { [self emu]->stepCycle(); } catch (tiara::Error &) { }
}

- (void)stepInto
{
    try { [self emu]->stepInto(); } catch (tiara::Error &) { }
}

- (void)stepOver
{
    try { [self emu]->stepOver(); } catch (tiara::Error &) { }
}

- (void)finishLine
{
    try { [self emu]->finishLine(); } catch (tiara::Error &) { }
}

- (void)finishFrame
{
    try { [self emu]->finishFrame(); } catch (tiara::Error &) { }
}

- (BOOL) isRom:(NSURL *)url
{
    return [MediaFileProxy typeOfUrl:url] == FileType::CART;
}

- (void)flash:(MediaFileProxy *)proxy exception:(ExceptionWrapper *)ex
{
    try {

        // Snapshots are the only files that can be flashed
        if (proxy.type == FileType::SNAPSHOT) {
            [self emu]->atari.loadSnapshot(*(Snapshot *)proxy->obj);
        }
    }
    catch (tiara::Error &error) { [ex save:error]; }
}

- (void)putAsync:(Cmd)type
{
    [self emu]->putAsync(type, 0);
}

- (void)putAsync:(Cmd)type value:(NSInteger)value
{
    [self emu]->putAsync(type, value);
}

- (void)putAsync:(Cmd)type value:(NSInteger)value value2:(NSInteger)value2
{
    [self emu]->putAsync(type, value, value2);
}

- (void)putAsync:(Cmd)type action:(GamePadCmd)cmd
{
    [self emu]->putAsync(type, cmd);
}

- (BOOL)getSwitch:(PanelSwitch)s
{
    return [self emu]->getSwitch(s);
}

- (void)setSwitchAsync:(PanelSwitch)s value:(BOOL)value
{
    [self emu]->setSwitchAsync(s, value);
}

- (void)paddleAsync:(NSInteger)port nr:(NSInteger)nr position:(double)pos
{
    [self emu]->paddleAsync(port, nr, pos);
}

- (void)movePaddleAsync:(NSInteger)port nr:(NSInteger)nr delta:(double)delta
{
    [self emu]->movePaddleAsync(port, nr, delta);
}

- (void)paddleButtonAsync:(NSInteger)port nr:(NSInteger)nr pressed:(BOOL)pressed
{
    [self emu]->paddleButtonAsync(port, nr, pressed);
}

@end


//
// Defaults
//

@implementation DefaultsProxy

- (DefaultsAPI *)props
{
    return (DefaultsAPI *)obj;
}

- (void)load:(NSURL *)url exception:(ExceptionWrapper *)ex
{
    try { return [self props]->load([url fileSystemRepresentation]); }
    catch (tiara::Error &error) { [ex save:error]; }
}

- (void)save:(NSURL *)url exception:(ExceptionWrapper *)ex
{
    try { return [self props]->save([url fileSystemRepresentation]); }
    catch (tiara::Error &error) { [ex save:error]; }
}

- (void)register:(NSString *)key value:(NSString *)value
{
    [self props]->setFallback(string([key UTF8String]), string([value UTF8String]));
}

- (NSString *)getString:(NSString *)key
{
    auto result = [self props]->getRaw([key UTF8String]);
    return @(result.c_str());
}

- (NSInteger)getInt:(NSString *)key
{
    return [self props]->get([key UTF8String]);
}

- (NSInteger)getOpt:(Opt)option
{
    return [self props]->get(option);
}

- (NSInteger)getOpt:(Opt)option nr:(NSInteger)nr
{
    return [self props]->get(option, nr);
}

- (void)setKey:(NSString *)key value:(NSString *)value
{
    [self props]->set(string([key UTF8String]), string([value UTF8String]));
}

- (void)setOpt:(Opt)option value:(NSInteger)value
{
    [self props]->set(option, value);
}

- (void)setOpt:(Opt)option nr:(NSInteger)nr value:(NSInteger)value
{
    [self props]->set(option, value, {nr});
}

- (void)removeAll
{
    [self props]->remove();
}

- (void)removeKey:(NSString *)key
{
    [self props]->remove(string([key UTF8String]));
}

- (void)remove:(Opt)option
{
    [self props]->remove(option);
}

- (void)remove:(Opt) option nr:(NSInteger)nr
{
    [self props]->remove(option, {nr});
}

@end


//
// Guards
//

@implementation GuardsProxy

- (GuardsAPI *)guards
{
    return (GuardsAPI *)obj;
}

- (NSInteger)count
{
    return [self guards]->elements();
}

- (NSInteger)addr:(NSInteger)nr
{
    auto guard = [self guards]->guardNr(nr);
    return guard ? (*guard).addr : 0;
}

- (BOOL)isSet:(NSInteger)nr
{
    auto guard = [self guards]->guardNr(nr);
    return guard.has_value();
}

- (BOOL)isSetAt:(NSInteger)addr
{
    auto guard = [self guards]->guardAt(u32(addr));
    return guard.has_value();
}

- (void)setAt:(NSInteger)addr exception:(ExceptionWrapper *)ex
{
    try { [self guards]->setAt((u32)addr); }
    catch (tiara::Error &error) { [ex save:error]; }
}

- (void)remove:(NSInteger)nr exception:(ExceptionWrapper *)ex
{
    try { [self guards]->remove(nr); }
    catch (tiara::Error &error) { [ex save:error]; }
}

- (void)removeAt:(NSInteger)addr exception:(ExceptionWrapper *)ex
{
    try { [self guards]->removeAt((u32)addr); }
    catch (tiara::Error &error) { [ex save:error]; }
}

- (void)removeAll
{
    try { [self guards]->removeAll(); } catch (tiara::Error &) { }
}

- (void)replace:(NSInteger)nr addr:(NSInteger)addr exception:(ExceptionWrapper *)ex
{
    try { [self guards]->moveTo(nr, (u32)addr); }
    catch (tiara::Error &error) { [ex save:error]; }
}

- (BOOL)isEnabled:(NSInteger)nr
{
    auto guard = [self guards]->guardNr(nr);
    return guard ? (*guard).enabled : false;
}

- (BOOL)isEnabledAt:(NSInteger)addr
{
    auto guard = [self guards]->guardAt(u32(addr));
    return guard ? (*guard).enabled : false;
}

- (BOOL)isDisabled:(NSInteger)nr
{
    auto guard = [self guards]->guardNr(nr);
    return guard ? (*guard).enabled == false : false;
}

- (BOOL)isDisabledAt:(NSInteger)addr
{
    auto guard = [self guards]->guardAt(u32(addr));
    return guard ? (*guard).enabled == false : false;
}

- (void)enable:(NSInteger)nr exception:(ExceptionWrapper *)ex
{
    try { [self guards]->enable(nr); }
    catch (tiara::Error &error) { [ex save:error]; }
}

- (void)enableAt:(NSInteger)addr exception:(ExceptionWrapper *)ex
{
    try { [self guards]->enableAt((u32)addr); }
    catch (tiara::Error &error) { [ex save:error]; }
}

- (void)disable:(NSInteger)nr exception:(ExceptionWrapper *)ex
{
    try { [self guards]->disable(nr); }
    catch (tiara::Error &error) { [ex save:error]; }
}

- (void)disableAt:(NSInteger)addr exception:(ExceptionWrapper *)ex
{
    try { [self guards]->disableAt((u32)addr); }
    catch (tiara::Error &error) { [ex save:error]; }
}

@end


//
// Atari
//

@implementation AtariProxy

- (AtariAPI *)atari
{
    return (AtariAPI *)obj;
}

- (AtariInfo)info
{
    return [self atari]->getInfo();
}

- (AtariInfo)cachedInfo
{
    return [self atari]->getCachedInfo();
}

- (NSInteger)autoInspectionMask
{
    return (NSInteger)[self atari]->getAutoInspectionMask();
}

- (void)setAutoInspectionMask:(NSInteger)mask
{
    return [self atari]->setAutoInspectionMask(u64(mask));
}

- (EventSlotInfo)cachedSlotInfo:(NSInteger)slot
{
    // return [self atari]->getSlotInfo(slot);
    return [self atari]->getCachedInfo().slotInfo[slot];
}

- (RVMProxy *)rvm
{
    auto info = [self atari]->getRVMInfo();
    return info ? [[RVMProxy alloc] initWith:new RVMInfo(*info)] : nil;
}

- (BOOL)isWorkspaceOption:(NSInteger)opt
{
    return [self atari]->isWorkspaceOption(Opt(opt));
}

- (void)loadVm:(NSURL *)url exception:(ExceptionWrapper *)ex
{
    try { [self atari]->loadVm([url fileSystemRepresentation]); }
    catch (const std::exception &error) { [ex save:error]; }
}

- (void)saveVmAsAsync:(NSURL *)url
{
    [self atari]->saveVmAsAsync([url fileSystemRepresentation]);
}

- (void)saveSnapshotAsync:(Compressor)c
{
    [self atari]->saveSnapshotAsync(c);
}

- (void)removeSnapshot:(NSString *)uuid exception:(ExceptionWrapper *)ex
{
    try { [self atari]->removeSnapshot(utl::UUID::fromString([uuid UTF8String])); }
    catch (const std::exception &error) { [ex save:error]; }
}

+ (NSInteger)maxSnapshots
{
    return AtariAPI::defaultSnapshotLimit();
}

- (NSString *)saveScreenshot:(NSData *)data extension:(NSString *)ext exception:(ExceptionWrapper *)ex
{
    try {

        auto uuid = [self atari]->saveScreenshot((const u8 *)data.bytes, isize(data.length),
                                               [ext UTF8String]);
        return @(uuid.toString().c_str());

    } catch (const std::exception &error) { [ex save:error]; }
    return nil;
}

- (void)removeScreenshot:(NSString *)uuid exception:(ExceptionWrapper *)ex
{
    try { [self atari]->removeScreenshot(utl::UUID::fromString([uuid UTF8String])); }
    catch (const std::exception &error) { [ex save:error]; }
}

- (MediaFileProxy *)takeSnapshot:(Compressor)compressor
{
    return [MediaFileProxy make:[self atari]->takeSnapshot(compressor).release()];
}

@end


//
// CPU
//

@implementation CPUProxy

@synthesize breakpoints;
@synthesize watchpoints;

- (instancetype)initWith:(void *)ref
{
    if (self = [super init]) {

        obj = ref;
        CPUAPI *cpu = (CPUAPI *)ref;
        breakpoints = [[GuardsProxy alloc] initWith:&cpu->breakpoints];
        watchpoints = [[GuardsProxy alloc] initWith:&cpu->watchpoints];
    }
    return self;
}

- (CPUAPI *)cpu
{
    return (CPUAPI *)obj;
}

- (CPUInfo)info
{
    return [self cpu]->getInfo();
}

- (CPUInfo)cachedInfo
{
    return [self cpu]->getCachedInfo();
}

- (NSInteger)loggedInstructions
{
    return [self cpu]->debugger.loggedInstructions();
}

- (void)clearLog
{
    [self cpu]->debugger.clearLog();
}

- (void)setHex
{
    DasmNumberFormat instrFormat = {

        .prefix = "",
        .radix = 16,
        .upperCase = true,
        .fill = '0',
        .plainZero = false
    };

    DasmNumberFormat dataFormat = {

        .prefix = "",
        .radix = 16,
        .upperCase = true,
        .fill = '0',
        .plainZero = false
    };

    [self cpu]->debugger.setNumberFormat(instrFormat, dataFormat);
}

- (void)setDec
{
    DasmNumberFormat instrFormat = {

        .prefix = "",
        .radix = 10,
        .upperCase = true,
        .fill = '\0',
        .plainZero = false
    };

    DasmNumberFormat dataFormat = {

        .prefix = "",
        .radix = 10,
        .upperCase = true,
        .fill = '0',
        .plainZero = false
    };

    [self cpu]->debugger.setNumberFormat(instrFormat, dataFormat);
}

- (NSString *)disassemble:(NSInteger)addr format:(NSString *)fmt length:(NSInteger *)len
{
    isize length = 0;
    auto result = [self cpu]->debugger.disassemble(u16(addr), [fmt UTF8String], &length);
    *len = (NSInteger)length;
    return @(result.c_str());
}

- (NSString *)disassembleRecorded:(NSInteger)addr format:(NSString *)fmt length:(NSInteger *)len
{
    isize length = 0;
    auto result = [self cpu]->debugger.disassembleRecorded(isize(addr), [fmt UTF8String], &length);
    *len = (NSInteger)length;
    return @(result.c_str());
}

- (GuardInfo) guardInfo:(Guard *)guard
{
    GuardInfo result;

    result.addr = guard ? guard->addr : 0;
    result.enabled = guard ? guard->enabled : 0;
    // result.hits = guard ? guard->hits : 0;
    result.ignore = guard ? guard->ignore : 0;

    return result;
}

@end


//
// PIA
//

@implementation PIAProxy

- (PIAAPI *)pia
{
    return (PIAAPI *)obj;
}

- (PIAConfig)config
{
    return [self pia]->getConfig();
}

- (PIAInfo)info
{
    return [self pia]->getInfo();
}

- (PIAInfo)cachedInfo
{
    return [self pia]->getCachedInfo();
}

@end


//
// Memory
//

// Puts a number of spaces in front of each number of a memory dump
static NSString *padded(const string &dump, isize pad)
{
    string result, spaces(pad, ' ');
    std::istringstream ss(dump);
    for (string item; ss >> item;) result += spaces + item;

    return @(result.c_str());
}

@implementation MemoryProxy

- (MemoryAPI *)mem
{
    return (MemoryAPI *)obj;
}

- (MemConfig)config
{
    return [self mem]->getConfig();
}

- (MemInfo)info
{
    return [self mem]->getInfo();
}

- (MemInfo)cachedInfo
{
    return [self mem]->getCachedInfo();
}

- (NSInteger)peek:(NSInteger)addr
{
    return [self mem]->peek(u16(addr));
}

- (void)poke:(NSInteger)addr value:(NSInteger)value
{
    [self mem]->poke(u16(addr), u8(value));
}

- (NSString *)hexDump:(NSInteger)addr bytes:(NSInteger)bytes src:(MemType)src
{
    return padded([self mem]->debugger.hexDump(src, (u16)addr, bytes), 2);
}

- (NSString *)decDump:(NSInteger)addr bytes:(NSInteger)bytes src:(MemType)src
{
    return padded([self mem]->debugger.decDump(src, (u16)addr, bytes), 1);
}

- (NSString *)ascDump:(NSInteger)addr bytes:(NSInteger)bytes src:(MemType)src
{
    return @([self mem]->debugger.ascDump(src, (u16)addr, bytes).c_str());
}

- (void)drawHeatmap:(u32 *)buffer w:(NSInteger)w h:(NSInteger)h
{
    [self mem]->drawHeatmap(buffer, w, h);
}

@end


//
// TIA
//

@implementation TIAProxy

- (TIAAPI *)tia
{
    return (TIAAPI *)obj;
}

- (TIATraits)traits
{
    return [self tia]->getTraits();
}

- (TIAConfig)config
{
    return [self tia]->getConfig();
}

- (TIAInfo)info
{
    return [self tia]->getInfo();
}

- (TIAMetrics)stats
{
    return [self tia]->getMetrics();
}

- (TIAInfo)cachedInfo
{
    return [self tia]->getCachedInfo();
}

- (NSColor *)color:(NSInteger)nr
{
    assert (0 <= nr && nr < 128);

    u32 color = [self tia]->getColor(nr);
    u8 r = color & 0xFF;
    u8 g = (color >> 8) & 0xFF;
    u8 b = (color >> 16) & 0xFF;

    return [NSColor colorWithCalibratedRed:(float)r/255.0
                                     green:(float)g/255.0
                                      blue:(float)b/255.0
                                     alpha:1.0];
}

- (UInt32)rgbaColor:(NSInteger)nr palette:(Palette)palette
{
    assert (0 <= nr && nr < 16);
    return [self tia]->getColor((unsigned)nr, palette);
}

/*
- (void)setColor:(TIARegister)reg color:(NSColor *)color
{
    auto r = u8(color.redComponent * 255.0);
    auto g = u8(color.greenComponent * 255.0);
    auto b = u8(color.blueComponent * 255.0);
    [self tia]->setColor(reg, r, g, b);
}
*/

- (void)lockReg:(TIARegister)reg
{
    assert (0 <= long(reg) && long(reg) < 64);
    [self tia]->lockReg(reg);
}

- (void)unlockReg:(TIARegister)reg
{
    assert (0 <= long(reg) && long(reg) < 64);
    [self tia]->unlockReg(reg);
}

- (void)toggleRegLock:(TIARegister)reg
{
    assert (0 <= long(reg) && long(reg) < 64);
    [self tia]->toggleRegLock(reg);
}

@end


//
// Audio port
//

@implementation AudioPortProxy

- (AudioPortAPI *)port
{
    return (AudioPortAPI *)obj;
}

- (AudioPortMetrics)stats
{
    return [self port]->getMetrics();
}

- (NSInteger)copyMono:(float *)target size:(NSInteger)n
{
    return [self port]->copyMono(target, n);
}

- (NSInteger)copyStereo:(float *)target1 buffer2:(float *)target2 size:(NSInteger)n
{
    return [self port]->copyStereo(target1, target2, n);
}

- (NSInteger)copyInterleaved:(float *)target size:(NSInteger)n
{
    return [self port]->copyInterleaved(target, n);
}

- (float)drawWaveform:(u32 *)buffer
                    w:(NSInteger)w
                    h:(NSInteger)h
                scale:(float)s
                color:(u32)c
               source:(NSInteger)source
{
    return [self port]->draw(buffer, w, h, s, c, source);
}

- (float)drawWaveform:(u32 *)buffer
                 size:(NSSize)size
                scale:(float)s
                color:(u32)c
               source:(NSInteger)source
{
    return [self drawWaveform:buffer
                            w:(NSInteger)size.width
                            h:(NSInteger)size.height
                        scale:s
                        color:c
                       source:source];
}

@end


//
// Video port
//

@implementation VideoPortProxy

- (VideoPortAPI *)port
{
    return (VideoPortAPI *)obj;
}

- (const u32 *)texture
{
    return [self port]->getTexture();
}

- (const u32 *)xrayTexture
{
    return [self port]->getXrayTexture();
}

@end


//
// Control port
//

@implementation ControlPortProxy

@synthesize paddle;
@synthesize joystick;

- (instancetype) initWith:(void *)ref
{
    if (self = [super initWith:ref]) {

        ControlPortAPI *port = (ControlPortAPI *)obj;
        joystick = [[JoystickProxy alloc] initWith:&port->joystick];
        paddle = [[PaddleProxy alloc] initWith:&port->paddle];
    }
    return self;
}

- (ControlPortAPI *)port
{
    return (ControlPortAPI *)obj;
}

@end


//
// Cartridge port
//

@implementation CartPortProxy

- (CartPortAPI *)cartPort
{
    return (CartPortAPI *)obj;
}

- (CartType)type
{
    return [self cartPort]->getCartridgeTraits().type;
}

- (NSString *)title
{
    return @([self cartPort]->getCartridgeTraits().title.c_str());
}

- (NSString *)sha1
{
    return @([self cartPort]->getCartridgeTraits().sha1.c_str());
}

- (CartVideo)video
{
    return [self cartPort]->getCartridgeTraits().video;
}

- (CartController)controller
{
    return [self cartPort]->getCartridgeTraits().controller;
}

- (void)attachCartridge:(NSURL *)url reset:(BOOL)reset exception:(ExceptionWrapper *)ex
{
    try { [self cartPort]->attachCartridge(string([url fileSystemRepresentation]), reset); }
    catch (tiara::Error &error) { [ex save:error]; }
}

- (void)attachTestCartridge
{
    try { [self cartPort]->attachTestCartridge(); } catch (tiara::Error &) { }
}

- (void)detachCartridge
{
    try { [self cartPort]->detachCartridge(); } catch (tiara::Error &) { }
}

@end


//
// Joystick
//

@implementation JoystickProxy

- (JoystickAPI *)joystick
{
    return (JoystickAPI *)obj;
}

- (JoystickConfig)config
{
    return [self joystick]->getConfig();
}

- (JoystickInfo)info
{
    return [self joystick]->getInfo();
}

- (JoystickInfo)cachedInfo
{
    return [self joystick]->getCachedInfo();
}

- (void)trigger:(GamePadAction)event
{
    [self joystick]->trigger(event);
}

@end


//
// Paddle
//

@implementation PaddleProxy

- (PaddleAPI *)paddle
{
    return (PaddleAPI *)obj;
}

- (PaddleInfo)info
{
    return [self paddle]->getInfo();
}

- (PaddleInfo)cachedInfo
{
    return [self paddle]->getCachedInfo();
}

@end


//
// XRay
//

@implementation XRayProxy

- (XRayAPI *)xray
{
    return (XRayAPI *)obj;
}

- (XRayConfig)config
{
    return [self xray]->getConfig();
}

@end


//
// Logic analyzer
//

@implementation LogicAnalyzerProxy
{
    std::vector<LogicAnalyzerSample> trace;
}

- (LogicAnalyzerAPI *)la
{
    return (LogicAnalyzerAPI *)obj;
}

- (LogicAnalyzerConfig)config
{
    return [self la]->getConfig();
}

- (NSInteger)fetchTrace
{
    trace = [self la]->getTrace();
    return (NSInteger)trace.size();
}

- (NSInteger)frame:(NSInteger)nr
{
    return nr >= 0 && nr < (NSInteger)trace.size() ? trace[nr].frame : 0;
}

- (NSInteger)vpos:(NSInteger)nr
{
    return nr >= 0 && nr < (NSInteger)trace.size() ? trace[nr].vpos : 0;
}

- (NSInteger)hpos:(NSInteger)nr
{
    return nr >= 0 && nr < (NSInteger)trace.size() ? trace[nr].hpos : 0;
}

- (NSInteger)cycle:(NSInteger)nr
{
    return nr >= 0 && nr < (NSInteger)trace.size() ? trace[nr].cycle : -1;
}

- (BOOL)read:(NSInteger)nr
{
    return nr >= 0 && nr < (NSInteger)trace.size() ? trace[nr].read : YES;
}

- (BOOL)rdy:(NSInteger)nr
{
    return nr >= 0 && nr < (NSInteger)trace.size() ? trace[nr].state.is(XRAY_RDY) : YES;
}

- (NSInteger)reg:(NSInteger)nr
{
    if (nr < 0 || nr >= (NSInteger)trace.size()) return -1;
    return trace[nr].state.reg == TIA_VOID ? -1 : (NSInteger)trace[nr].state.reg;
}

- (NSInteger)xrayChannel:(NSInteger)nr
{
    NSInteger reg = [self reg:nr];
    if (reg < 0) return -1;

    auto channel = Tiara::getXRayChannel(TIARegister(reg));
    return channel ? (NSInteger)*channel : -1;
}

- (NSInteger)addrBus:(NSInteger)nr
{
    return nr >= 0 && nr < (NSInteger)trace.size() ? trace[nr].state.addrBus : -1;
}

- (NSInteger)dataBus:(NSInteger)nr
{
    return nr >= 0 && nr < (NSInteger)trace.size() ? trace[nr].state.dataBus : -1;
}

- (NSInteger)value:(NSInteger)nr channel:(NSInteger)channel
{
    if (nr < 0 || nr >= (NSInteger)trace.size()) return -1;
    if (channel < 0 || channel >= LA_CHANNEL_COUNT) return -1;
    return trace[nr].values[channel];
}

- (NSString *)symbolize:(NSInteger)addr read:(BOOL)read
{
    return @(Tiara::symbolize(u16(addr), read).c_str());
}

@end


//
// Remote manager
//

@implementation RemoteManagerProxy

- (RemoteManagerAPI *)manager
{
    return (RemoteManagerAPI *)obj;
}

+ (instancetype)make:(RemoteManagerAPI *)manager
{
    if (manager == nullptr) { return nil; }

    RemoteManagerProxy *proxy = [[self alloc] initWith: manager];
    return proxy;
}

- (RemoteManagerInfo)info
{
    return [self manager]->getInfo();
}

@end


//
// RetroShell
//

@implementation RetroShellProxy

- (RetroShellAPI *)shell
{
    return (RetroShellAPI *)obj;
}

+ (instancetype)make:(RetroShellAPI *)shell
{
    if (shell == nullptr) { return nil; }
    
    RetroShellProxy *proxy = [[self alloc] initWith: shell];
    return proxy;
}

-(NSInteger)cursorRel
{
	return [self shell]->cursorRel();
}

-(NSString *)getText
{
	return @([self shell]->text().c_str());
}

- (void)pressKey:(char)c
{
	[self shell]->press(c);
}

- (void)pressSpecialKey:(RSKey)key
{
    [self shell]->press(key);
}

- (void)pressSpecialKey:(RSKey)key shift:(BOOL)shift
{
    [self shell]->press(key, shift);
}

- (void)executeScript:(MediaFileProxy *)file
{
    if (!file.data) return;
    [self shell]->execScript(std::string((const char *)file.data.bytes, file.data.length));
}

- (void)executeString:(NSString *)str
{
    [self shell]->execScript(std::string([str UTF8String]));
}

@end


//
// MediaFile
//

@implementation ZipArchiveProxy

- (utl::ZipArchive *)zip
{
    return (utl::ZipArchive *)obj;
}

+ (instancetype)openWithUrl:(NSURL *)url exception:(ExceptionWrapper *)ex
{
    try {
        return [[self alloc] initWith:new utl::ZipArchive([url fileSystemRepresentation])];
    } catch (const std::exception &error) { [ex save:error]; }
    return nil;
}

- (void)dealloc
{
    delete [self zip];
}

- (NSArray<NSString *> *)files
{
    NSMutableArray<NSString *> *result = [NSMutableArray new];

    for (const auto &name : [self zip]->listFiles()) {

        // Most archives store the names in UTF-8. Old ones use the code page of the author's computer.
        NSString *str = [NSString stringWithUTF8String:name.c_str()];
        if (!str) str = [NSString stringWithCString:name.c_str() encoding:NSISOLatin1StringEncoding];

        // Archives created on Windows may contain backslashes
        [result addObject:[str stringByReplacingOccurrencesOfString:@"\\" withString:@"/"]];
    }
    return result;
}

- (NSData *)uncompress:(NSInteger)nr limit:(NSInteger)limit exception:(ExceptionWrapper *)ex
{
    try {

        [self zip]->sizeLimit = limit;
        const auto data = [self zip]->uncompress([self zip]->listFiles().at(nr));
        return [NSData dataWithBytes:data.data() length:data.size()];

    } catch (const std::exception &error) { [ex save:error]; }
    return nil;
}

- (BOOL)unpack:(NSInteger)nr to:(NSURL *)url exception:(ExceptionWrapper *)ex
{
    try {

        const auto name = [self zip]->listFiles().at(nr);
        const auto target = fs::path([url fileSystemRepresentation]);

        // The archive decides about the location inside the folder. Move the file up afterwards.
        const auto folder = target.parent_path() / ".unpacked";
        fs::create_directories(folder);

        [self zip]->sizeLimit = 1024 * 1024 * 1024;
        [self zip]->uncompress(name, folder);
        fs::rename(folder / name, target);
        fs::remove_all(folder);
        return YES;

    } catch (const std::exception &error) { [ex save:error]; }
    return NO;
}

@end

@implementation RVMProxy

- (RVMInfo *)info
{
    return (RVMInfo *)obj;
}

+ (instancetype)openWithUrl:(NSURL *)url exception:(ExceptionWrapper *)ex
{
    using namespace retro::vault;

    try {

        RVMFile rvm(RVMFile::Open, [url fileSystemRepresentation]);
        return [[self alloc] initWith:new RVMInfo { rvm.root(), rvm.getManifest() }];

    } catch (const std::exception &error) { [ex save:error]; }
    return nil;
}

- (void)dealloc
{
    delete [self info];
}

- (NSURL *)url
{
    return [NSURL fileURLWithPath:@([self info]->path.c_str())];
}

- (NSURL *)workspaceUrl
{
    auto path = [self info]->path / retro::vault::RVMFile::workspaceDir;
    return [NSURL fileURLWithPath:@(path.c_str())];
}

- (NSURL *)mediaUrl
{
    auto path = [self info]->path / retro::vault::RVMFile::mediaDir;
    return [NSURL fileURLWithPath:@(path.c_str())];
}

- (NSURL *)screenshotUrl
{
    auto path = [self info]->path / retro::vault::RVMFile::screenshotDir;
    return [NSURL fileURLWithPath:@(path.c_str())];
}

- (NSString *)name
{
    return @([self info]->manifest.name.c_str());
}

- (BOOL)isAtari2600
{
    return [self info]->manifest.isAtari2600();
}

- (BOOL)isReadOnly
{
    return [self info]->manifest.isReadOnly();
}

- (NSInteger)snapshotCount
{
    return [self info]->manifest.numSnapshots();
}

- (const retro::vault::SnapshotInfo *)snapshotInfo:(NSInteger)nr
{
    return [self info]->manifest.lookupSnapshot(isize(nr));
}

- (NSString *)snapshotUuid:(NSInteger)nr
{
    auto *info = [self snapshotInfo:nr];
    return info ? @(info->uuid.toString().c_str()) : nil;
}

- (NSDate *)snapshotDate:(NSInteger)nr
{
    auto *info = [self snapshotInfo:nr];
    return info ? [NSDate dateWithTimeIntervalSince1970:NSTimeInterval(info->created)] : nil;
}

- (NSURL *)snapshotUrl:(NSInteger)nr
{
    auto *info = [self snapshotInfo:nr];
    if (!info) return nil;
    auto path = [self info]->path / retro::vault::RVMFile::snapshotDir / info->binary;
    return [NSURL fileURLWithPath:@(path.c_str())];
}

- (NSURL *)snapshotPreviewUrl:(NSInteger)nr
{
    auto *info = [self snapshotInfo:nr];
    if (!info || info->screenshot.empty()) return nil;
    auto path = [self info]->path / retro::vault::RVMFile::snapshotDir / info->screenshot;
    return [NSURL fileURLWithPath:@(path.c_str())];
}

- (NSInteger)screenshotCount
{
    return [self info]->manifest.numScreenshots();
}

- (const retro::vault::ScreenshotInfo *)screenshotInfo:(NSInteger)nr
{
    auto &list = [self info]->manifest.screenshots;
    return nr >= 0 && nr < NSInteger(list.size()) ? &list[nr] : nullptr;
}

- (NSString *)screenshotUuid:(NSInteger)nr
{
    auto *info = [self screenshotInfo:nr];
    return info ? @(info->uuid.toString().c_str()) : nil;
}

- (NSDate *)screenshotDate:(NSInteger)nr
{
    auto *info = [self screenshotInfo:nr];
    return info ? [NSDate dateWithTimeIntervalSince1970:NSTimeInterval(info->created)] : nil;
}

- (NSURL *)screenshotFileUrl:(NSInteger)nr
{
    auto *info = [self screenshotInfo:nr];
    if (!info) return nil;
    auto path = [self info]->path / retro::vault::RVMFile::screenshotDir / info->file;
    return [NSURL fileURLWithPath:@(path.c_str())];
}

@end

@implementation MediaFileProxy
{
    FileType fileType;
}

@synthesize url;
@synthesize data;

- (Snapshot *)snapshot
{
    return (Snapshot *)obj;
}

- (void)dealloc
{
    delete [self snapshot];
}

+ (FileType)typeOfUrl:(NSURL *)url
{
    if (!url) return FileType::UNKNOWN;
    auto path = fs::path([url fileSystemRepresentation]);
    auto ext = utl::uppercased(path.extension().string());

    if (!fs::is_regular_file(path) || fs::file_size(path) == 0) return FileType::UNKNOWN;
    if (ext == ".A26" || ext == ".BIN") return FileType::CART;
    if (retro::vault::CartDetector::typeOf(path) != CartType::UNKNOWN) return FileType::CART;
    if (Snapshot::isCompatible(path)) return FileType::SNAPSHOT;
    if (ext == ".RETROSH") return FileType::SCRIPT;
    return FileType::UNKNOWN;
}

- (instancetype)initWithType:(FileType)t
{
    if (self = [super init]) { fileType = t; }
    return self;
}

+ (instancetype)make:(void *)snapshot
{
    if (!snapshot) return nil;
    MediaFileProxy *proxy = [[self alloc] initWithType:FileType::SNAPSHOT];
    proxy->obj = snapshot;
    return proxy;
}

+ (instancetype)makeWithFile:(NSString *)path
                   exception:(ExceptionWrapper *)ex
{
    return [self makeWithFile:path type:[self typeOfUrl:[NSURL fileURLWithPath:path]] exception:ex];
}

+ (instancetype)makeWithFile:(NSString *)path
                        type:(FileType)type
                   exception:(ExceptionWrapper *)ex
{
    try {

        auto fspath = fs::path([path fileSystemRepresentation]);

        if (!fs::is_regular_file(fspath)) throw IOError(IOError::FILE_NOT_FOUND, fspath);

        switch (type) {

            case FileType::SNAPSHOT:

                return [self make:new Snapshot(fspath)];

            case FileType::CART:
            case FileType::SCRIPT:
            {
                auto detected = [self typeOfUrl:[NSURL fileURLWithPath:path]];
                if (detected != type) throw IOError(IOError::FILE_TYPE_MISMATCH, fspath);

                NSData *contents = [NSData dataWithContentsOfFile:path];
                if (!contents) throw IOError(IOError::FILE_CANT_READ, fspath);

                MediaFileProxy *proxy = [[self alloc] initWithType:type];
                proxy->url = [NSURL fileURLWithPath:path];
                proxy->data = contents;
                return proxy;
            }
            default:
                throw IOError(IOError::FILE_TYPE_UNSUPPORTED, fspath);
        }
    }
    catch (tiara::Error &error) { [ex save:error]; return nil; }
}

+ (instancetype)makeWithBuffer:(const void *)buf length:(NSInteger)len
                          type:(FileType)type
                     exception:(ExceptionWrapper *)ex
{
    try {

        switch (type) {

            case FileType::SNAPSHOT:

                return [self make:new Snapshot((const u8 *)buf, len)];

            case FileType::SCRIPT:
            {
                MediaFileProxy *proxy = [[self alloc] initWithType:type];
                proxy->data = [NSData dataWithBytes:buf length:len];
                return proxy;
            }
            default:
                throw IOError(IOError::FILE_TYPE_UNSUPPORTED);
        }
    }
    catch (tiara::Error &error) { [ex save:error]; return nil; }
}

- (FileType)type
{
    return fileType;
}

- (u64)fnv
{
    if ([self snapshot]) return [self snapshot]->fnv64();
    return data ? utl::Hashable::fnv64((const u8 *)data.bytes, (isize)data.length) : 0;
}

- (NSInteger)size
{
    if ([self snapshot]) return [self snapshot]->getSize();
    return data ? (NSInteger)data.length : 0;
}

- (BOOL)compressed
{
    return [self snapshot] ? [self snapshot]->isCompressed() : NO;
}

- (void)writeToFile:(NSString *)path exception:(ExceptionWrapper *)ex
{
    try {

        if ([self snapshot]) {
            [self snapshot]->writeToFile(fs::path([path fileSystemRepresentation]));
        } else if (data && ![data writeToFile:path atomically:YES]) {
            throw IOError(IOError::FILE_CANT_WRITE, fs::path([path fileSystemRepresentation]));
        }
    }
    catch (tiara::Error &err) { [ex save:err]; }
}

- (NSImage *)previewImage
{
    // Return cached image (if any)
    if (preview) { return preview; }

    // Only snapshots have a preview image
    if (![self snapshot]) { return nil; }

    // Get dimensions and data
    auto size = [self snapshot]->previewImageSize();
    auto pixels = (unsigned char *)[self snapshot]->previewImageData();

    // Create preview image
    if (pixels) {

        NSBitmapImageRep *rep = [[NSBitmapImageRep alloc]
                                 initWithBitmapDataPlanes: &pixels
                                 pixelsWide:size.first
                                 pixelsHigh:size.second
                                 bitsPerSample:8
                                 samplesPerPixel:4
                                 hasAlpha:true
                                 isPlanar:false
                                 colorSpaceName:NSCalibratedRGBColorSpace
                                 bytesPerRow:4*size.first
                                 bitsPerPixel:32];

        preview = [[NSImage alloc] initWithSize:[rep size]];
        [preview addRepresentation:rep];
    }
    return preview;
}

- (time_t)timeStamp
{
    return [self snapshot] ? [self snapshot]->timestamp() : 0;
}

@end
