// -----------------------------------------------------------------------------
// This file is part of Tiara2600
//
// Copyright (C) Dirk W. Hoffmann. www.dirkwhoffmann.de
// Licensed under the GNU General Public License v3
//
// See https://www.gnu.org for license information
// -----------------------------------------------------------------------------

#import "tiaraconfig.h"
#import "TiaraTypes.h"
#import "utl/abilities/Compressible.h"
#import <Cocoa/Cocoa.h>
#import <MetalKit/MetalKit.h>

using namespace tiara;
using utl::Compressor;


//
// Forward declarations
//

@class ExceptionWrapper;

/* Receives the messages of the emulator.
 *
 * Messages are delivered on the main thread (hence the main actor on the Swift
 * side), in the order they were sent. The string that a message may carry is
 * passed on as an attachment, because the pointer in the message itself is
 * only valid while the emulator thread is delivering it. A message that
 * reports a failure carries the exception, which is nil otherwise.
 */
NS_SWIFT_UI_ACTOR
@protocol MessageListener <NSObject>

- (void)processMessage:(Message)msg attachment:(NSString *)attachment exception:(ExceptionWrapper *)exception;

@end

@class AudioPortProxy;
@class CartPortProxy;
@class EmulatorProxy;
@class AtariProxy;
@class PIAProxy;
@class Constants;
@class ControlPortProxy;
@class CPUProxy;
@class DefaultsProxy;
@class FileSystemProxy;
@class GuardsProxy;
@class JoystickProxy;
@class LogicAnalyzerProxy;
@class MediaFileProxy;
@class MemoryProxy;
@class PaddleProxy;
@class MyController;
@class RemoteManagerProxy;
@class RetroShellProxy;
@class RVMProxy;
@class TIAProxy;
@class VideoPortProxy;
@class XRayProxy;
@class ZipArchiveProxy;


//
// Constants
//

@interface Constants : NSObject {

}

@property (class, readonly) NSInteger texWidth;
@property (class, readonly) NSInteger texHeight;
@property (class, readonly) NSInteger firstVisiblePixel;
@property (class, readonly) NSInteger visiblePixels;

@end

// Names of the emulator's enumeration values (taken from the core)
@interface EnumNames : NSObject { }

+ (NSString *)tiaRegister:(TIARegister)value;
+ (NSString *)piaRegister:(PIARegister)value;
+ (NSString *)eventSlot:(EventSlot)value;
+ (NSString *)cartType:(CartType)value;
+ (NSString *)probe:(Probe)value;

@end


//
// Exception wrapper
//

@interface ExceptionWrapper : NSObject

@property (nonatomic, strong) NSNumber *fault;
@property (nonatomic, copy) NSString *key;
@property (nonatomic, copy) NSString *what;

@end


//
// Base proxies
//

@interface Proxy : NSObject {
    
    // Reference to the wrapped C++ instance
    @public void *obj;
}

- (instancetype) initWith:(void *)ref;

@end

@interface CoreComponentProxy : Proxy { }

@end


//
// Emulator
//

@interface EmulatorProxy : Proxy {

        
    AudioPortProxy *audioPort;
    CartPortProxy *cartPort;
    GuardsProxy *beamtraps;
    PIAProxy *pia;
    ControlPortProxy *port1;
    ControlPortProxy *port2;
    CPUProxy *cpu;
    LogicAnalyzerProxy *logicAnalyzer;
    MemoryProxy *mem;
    PaddleProxy *paddle;
    RetroShellProxy *retroShell;
    TIAProxy *tia;
    VideoPortProxy *videoPort;
    XRayProxy *xray;
}

@property (class, readonly, strong) DefaultsProxy *defaults;

@property (readonly, strong) AudioPortProxy *audioPort;
@property (readonly, strong) AtariProxy *atari;
@property (readonly, strong) CartPortProxy *cartPort;
@property (readonly, strong) GuardsProxy *beamtraps;
@property (readonly, strong) PIAProxy *pia;
@property (readonly, strong) ControlPortProxy *port1;
@property (readonly, strong) ControlPortProxy *port2;
@property (readonly, strong) CPUProxy *cpu;
@property (readonly, strong) LogicAnalyzerProxy *logicAnalyzer;
@property (readonly, strong) MemoryProxy *mem;
@property (readonly, strong) RemoteManagerProxy *remoteManager;
@property (readonly, strong) RetroShellProxy *retroShell;
@property (readonly, strong) TIAProxy *tia;
@property (readonly, strong) VideoPortProxy *videoPort;
@property (readonly, strong) XRayProxy *xray;

- (void)dealloc;
- (void)kill;

@property (class, readonly) NSString *build;
@property (class, readonly) NSString *version;

@property (readonly) EmulatorInfo info;
@property (readonly) EmulatorInfo cachedInfo;
@property (readonly) EmulatorMetrics stats;

@property (readonly) BOOL poweredOn;
@property (readonly) BOOL poweredOff;
@property (readonly) BOOL paused;
@property (readonly) BOOL running;
@property (readonly) BOOL suspended;
@property (readonly) BOOL halted;
@property (readonly) BOOL warping;
@property (readonly) BOOL tracking;

- (void)checkReady:(ExceptionWrapper *)ex;
- (void)powerOnAsync:(ExceptionWrapper *)ex;
- (void)powerOffAsync;
- (void)runAsync:(ExceptionWrapper *)ex;
- (void)pauseAsync;
- (void)halt;
- (void)suspend;
- (void)resume;
- (void)warpOnAsync;
- (void)warpOnAsync:(NSInteger)source;
- (void)warpOffAsync;
- (void)warpOffAsync:(NSInteger)source;
- (void)trackOnAsync;
- (void)trackOnAsync:(NSInteger)source;
- (void)trackOffAsync;
- (void)trackOffAsync:(NSInteger)source;

- (void)hardResetAsync;
- (void)softResetAsync;

- (void)stepCycle;
- (void)stepInto;
- (void)stepOver;
- (void)finishLine;
- (void)finishFrame;

- (void)launch:(ExceptionWrapper *)ex;
- (void)launch:(id<MessageListener>)listener exception:(ExceptionWrapper *)ex;
- (void)wakeUp;

- (NSInteger)get:(Opt)opt;
- (NSInteger)get:(Opt)opt id:(NSInteger)id;
- (NSInteger)get:(Opt)opt drive:(NSInteger)id;
- (BOOL)setAsync:(Opt)opt value:(NSInteger)val;
- (BOOL)setAsync:(Opt)opt enable:(BOOL)val;
- (BOOL)setAsync:(Opt)opt id:(NSInteger)id value:(NSInteger)val;
- (BOOL)setAsync:(Opt)opt id:(NSInteger)id enable:(BOOL)val;
- (BOOL)setAsync:(Opt)opt drive:(NSInteger)id value:(NSInteger)val;
- (BOOL)setAsync:(Opt)opt drive:(NSInteger)id enable:(BOOL)val;
- (void)exportConfig:(NSURL *)url exception:(ExceptionWrapper *)ex;

- (void)putAsync:(Cmd)cmd;
- (void)putAsync:(Cmd)type value:(NSInteger)value;
- (void)putAsync:(Cmd)type value:(NSInteger)value value2:(NSInteger)value2;
- (void)putAsync:(Cmd)type action:(GamePadCmd)cmd;

- (BOOL)getSwitch:(PanelSwitch)s;
- (void)setSwitchAsync:(PanelSwitch)s value:(BOOL)value;
- (void)paddleAsync:(NSInteger)port nr:(NSInteger)nr position:(double)pos;
- (void)movePaddleAsync:(NSInteger)port nr:(NSInteger)nr delta:(double)delta;
- (void)paddleButtonAsync:(NSInteger)port nr:(NSInteger)nr pressed:(BOOL)pressed;

- (BOOL)isRom:(NSURL *)url;


- (void)flash:(MediaFileProxy *)container exception:(ExceptionWrapper *)ex;

@end


//
// Defaults
//

@interface DefaultsProxy : Proxy { }

- (void)load:(NSURL *)url exception:(ExceptionWrapper *)ex;
- (void)save:(NSURL *)url exception:(ExceptionWrapper *)ex;

- (void)register:(NSString *)key value:(NSString *)value;

- (NSString *)getString:(NSString *)key;
- (NSInteger)getInt:(NSString *)key;
- (NSInteger)getOpt:(Opt)option;
- (NSInteger)getOpt:(Opt)option nr:(NSInteger)nr;

- (void)setKey:(NSString *)key value:(NSString *)value;
- (void)setOpt:(Opt)option value:(NSInteger)value;
- (void)setOpt:(Opt)option nr:(NSInteger)nr value:(NSInteger)value;

- (void)removeAll;
- (void)removeKey:(NSString *)key;
- (void)remove:(Opt)option;
- (void)remove:(Opt) option nr:(NSInteger)nr;

@end


//
// Guards
//

@interface GuardsProxy : Proxy { }

@property (readonly) NSInteger count;

- (NSInteger)addr:(NSInteger)nr;

- (BOOL)isSet:(NSInteger)nr;
- (BOOL)isSetAt:(NSInteger)addr;
- (void)setAt:(NSInteger)addr exception:(ExceptionWrapper *)ex;
- (void)remove:(NSInteger)nr exception:(ExceptionWrapper *)ex;
- (void)removeAt:(NSInteger)addr exception:(ExceptionWrapper *)ex;
- (void)removeAll;

- (void)replace:(NSInteger)nr addr:(NSInteger)addr exception:(ExceptionWrapper *)ex;

- (BOOL)isEnabled:(NSInteger)nr;
- (BOOL)isEnabledAt:(NSInteger)addr;
- (BOOL)isDisabled:(NSInteger)nr;
- (BOOL)isDisabledAt:(NSInteger)addr;

- (void)enable:(NSInteger)nr exception:(ExceptionWrapper *)ex;
- (void)enableAt:(NSInteger)addr exception:(ExceptionWrapper *)ex;
- (void)disable:(NSInteger)nr exception:(ExceptionWrapper *)ex;
- (void)disableAt:(NSInteger)addr exception:(ExceptionWrapper *)ex;

@end


//
// Atari
//

@interface AtariProxy : CoreComponentProxy { }

@property (readonly) AtariInfo info;
@property (readonly) AtariInfo cachedInfo;
- (EventSlotInfo)cachedSlotInfo:(NSInteger)slot;
@property NSInteger autoInspectionMask;

// The RVM the machine is stored in (a copy of its details), or nil
@property (readonly) RVMProxy *rvm;
- (BOOL)isWorkspaceOption:(NSInteger)opt;
- (void)loadVm:(NSURL *)url exception:(ExceptionWrapper *)ex;
- (void)saveVmAsAsync:(NSURL *)url NS_SWIFT_NAME(saveVmAsAsync(_:));
- (void)saveSnapshotAsync:(Compressor)c;
- (void)removeSnapshot:(NSString *)uuid exception:(ExceptionWrapper *)ex;
// The number of snapshots an RVM keeps (the GUI leaves the core's default)
@property (class, readonly) NSInteger maxSnapshots;
- (NSString *)saveScreenshot:(NSData *)data extension:(NSString *)ext exception:(ExceptionWrapper *)ex;
- (void)removeScreenshot:(NSString *)uuid exception:(ExceptionWrapper *)ex;

- (MediaFileProxy *)takeSnapshot:(Compressor)compressor;

@end


//
// CPU
//

@interface CPUProxy : CoreComponentProxy {

    GuardsProxy *breakpoints;
    GuardsProxy *watchpoints;
}

@property (readonly, strong) GuardsProxy *breakpoints;
@property (readonly, strong) GuardsProxy *watchpoints;

@property (readonly) CPUInfo info;
@property (readonly) CPUInfo cachedInfo;

- (NSInteger)loggedInstructions;
- (void)clearLog;

- (void)setHex;
- (void)setDec;

- (NSString *)disassemble:(NSInteger)addr format:(NSString *)fmt length:(NSInteger *)len;
- (NSString *)disassembleRecorded:(NSInteger)i format:(NSString *)fmt length:(NSInteger *)len;

@end


//
// PIA
//

@interface PIAProxy : CoreComponentProxy { }

@property (readonly) PIAConfig config;
@property (readonly) PIAInfo info;
@property (readonly) PIAInfo cachedInfo;

@end


//
// Memory
//

@interface MemoryProxy : CoreComponentProxy { }

@property (readonly) MemConfig config;
@property (readonly) MemInfo info;
@property (readonly) MemInfo cachedInfo;

- (NSString *)hexDump:(NSInteger)addr bytes:(NSInteger)bytes src:(MemType)src;
- (NSString *)decDump:(NSInteger)addr bytes:(NSInteger)bytes src:(MemType)src;
- (NSString *)ascDump:(NSInteger)addr bytes:(NSInteger)bytes src:(MemType)src;

- (void)drawHeatmap:(u32 *)buffer w:(NSInteger)w h:(NSInteger)h;

- (NSInteger)peek:(NSInteger)addr;
- (void)poke:(NSInteger)addr value:(NSInteger)value;

@end


//
// TIA
//

@interface TIAProxy : CoreComponentProxy { }

@property (readonly) TIATraits traits;
@property (readonly) TIAConfig config;
@property (readonly) TIAInfo info;
@property (readonly) TIAInfo cachedInfo;
@property (readonly) TIAMetrics stats;

- (NSColor *)color:(NSInteger)nr;
- (UInt32)rgbaColor:(NSInteger)nr palette:(Palette)palette;

- (void)lockReg:(TIARegister)reg;
- (void)unlockReg:(TIARegister)reg;
- (void)toggleRegLock:(TIARegister)reg;

@end


//
// Audio port
//

@interface AudioPortProxy : CoreComponentProxy { }

@property (readonly) AudioPortMetrics stats;

- (NSInteger)copyMono:(float *)target size:(NSInteger)n;
- (NSInteger)copyStereo:(float *)target1 buffer2:(float *)target2 size:(NSInteger)n;
- (NSInteger)copyInterleaved:(float *)target size:(NSInteger)n;

- (float)drawWaveform:(u32 *)buffer w:(NSInteger)w h:(NSInteger)h scale:(float)s color:(u32)c source:(NSInteger)source;
- (float)drawWaveform:(u32 *)buffer size:(NSSize)size scale:(float)s color:(u32)c source:(NSInteger)source;

@end


//
// Video port
//

@interface VideoPortProxy : CoreComponentProxy { }

@property (readonly) const u32 *texture;
@property (readonly) const u32 *xrayTexture;

@end


//
// Control port
//

@interface ControlPortProxy : CoreComponentProxy {

    JoystickProxy *joystick;
    PaddleProxy *paddle;
}

@property (readonly) JoystickProxy *joystick;
@property (readonly) PaddleProxy *paddle;

@end


//
// Cartridge port
//

@interface CartPortProxy : CoreComponentProxy { }

@property (readonly) CartType type;
@property (readonly) NSString *title;
@property (readonly) NSString *sha1;
@property (readonly) CartVideo video;
@property (readonly) CartController controller;

- (void)attachCartridge:(NSURL *)url reset:(BOOL)reset exception:(ExceptionWrapper *)ex;
- (void)attachTestCartridge;
- (void)detachCartridge;

@end


//
// Joystick
//

@interface JoystickProxy : CoreComponentProxy { }

@property (readonly) JoystickConfig config;
@property (readonly) JoystickInfo info;
@property (readonly) JoystickInfo cachedInfo;

- (void)trigger:(GamePadAction)event;

@end


//
// Paddle
//

@interface PaddleProxy : CoreComponentProxy { }

@property (readonly) PaddleInfo info;
@property (readonly) PaddleInfo cachedInfo;

@end


//
// XRay
//

@interface XRayProxy : Proxy { }

@property (readonly) XRayConfig config;

@end


//
// Logic analyzer
//

@interface LogicAnalyzerProxy : Proxy { }

@property (readonly) LogicAnalyzerConfig config;

// Fetches the recorded samples and returns their number. The accessors below
// read the fetched samples (0 = oldest).
- (NSInteger)fetchTrace;
- (NSInteger)frame:(NSInteger)nr;
- (NSInteger)vpos:(NSInteger)nr;
- (NSInteger)hpos:(NSInteger)nr;
- (NSInteger)cycle:(NSInteger)nr;       // CPU cycle
- (BOOL)read:(NSInteger)nr;             // Direction of the latest bus access
- (BOOL)rdy:(NSInteger)nr;              // Indicates if the CPU was running
- (NSInteger)reg:(NSInteger)nr;         // Written TIA register (-1 = none)
- (NSInteger)xrayChannel:(NSInteger)nr; // X-Ray channel of that write (-1 = none)
- (NSInteger)addrBus:(NSInteger)nr;
- (NSInteger)dataBus:(NSInteger)nr;
- (NSInteger)value:(NSInteger)nr channel:(NSInteger)channel;

// Returns the symbolic name of an address
- (NSString *)symbolize:(NSInteger)addr read:(BOOL)read;

@end


//
// Remote manager
//

@interface RemoteManagerProxy : Proxy { }

@property (readonly) RemoteManagerInfo info;

@end


//
// RetroShell
//

@interface RetroShellProxy : Proxy { }

@property (readonly) NSInteger cursorRel;

- (NSString *)getText;
- (void)pressKey:(char)c;
- (void)pressSpecialKey:(RSKey)key;
- (void)pressSpecialKey:(RSKey)key shift:(BOOL)shift;
- (void)executeScript:(MediaFileProxy *)file;
- (void)executeString:(NSString *)string;

@end


//
// MediaFile
//

/* Gives access to the files in a zip archive (see class MediaArchive in swiftlib).
 * The files are addressed by their position in 'files'.
 */
@interface ZipArchiveProxy : Proxy { }

+ (instancetype)openWithUrl:(NSURL *)url exception:(ExceptionWrapper *)ex;

// The names, including the folders inside the archive
@property (readonly) NSArray<NSString *> *files;

// Reads a file into memory. Returns nil on error or if the file exceeds the limit (in bytes).
- (NSData *)uncompress:(NSInteger)nr limit:(NSInteger)limit exception:(ExceptionWrapper *)ex;

// Writes a file to disk without loading it into memory. Returns NO on error.
- (BOOL)unpack:(NSInteger)nr to:(NSURL *)url exception:(ExceptionWrapper *)ex;

@end

/* The details of an RVM: its path and a copy of its manifest. The object does
 * not change when the RVM is written later. The machine's RVM is described by
 * AtariProxy.rvm, any other RVM by openWithUrl.
 */
@interface RVMProxy : Proxy { }

+ (instancetype)openWithUrl:(NSURL *)url exception:(ExceptionWrapper *)ex;

@property (readonly) NSURL *url;
@property (readonly) NSURL *workspaceUrl;
@property (readonly) NSURL *mediaUrl;
@property (readonly) NSURL *screenshotUrl;
@property (readonly) NSString *name;
@property (readonly) BOOL isAtari2600;
@property (readonly) BOOL isReadOnly;

// Snapshots, newest first
@property (readonly) NSInteger snapshotCount;
- (NSString *)snapshotUuid:(NSInteger)nr;
- (NSDate *)snapshotDate:(NSInteger)nr;
- (NSURL *)snapshotUrl:(NSInteger)nr;
- (NSURL *)snapshotPreviewUrl:(NSInteger)nr;

// Screenshots, newest first
@property (readonly) NSInteger screenshotCount;
- (NSString *)screenshotUuid:(NSInteger)nr;
- (NSDate *)screenshotDate:(NSInteger)nr;
- (NSURL *)screenshotFileUrl:(NSInteger)nr;

@end

/* A file the GUI handles: a snapshot (kept in memory), or a cartridge or a
 * script (kept as a path and the file's contents).
 */
@interface MediaFileProxy : Proxy
{
    NSImage *preview;
}

+ (FileType) typeOfUrl:(NSURL *)url;

+ (instancetype)make:(void *)snapshot;
+ (instancetype)makeWithFile:(NSString *)path exception:(ExceptionWrapper *)ex;
+ (instancetype)makeWithFile:(NSString *)path type:(FileType)t exception:(ExceptionWrapper *)ex;
+ (instancetype)makeWithBuffer:(const void *)buf length:(NSInteger)len type:(FileType)t exception:(ExceptionWrapper *)ex;

@property (readonly) FileType type;
@property (readonly, strong) NSURL *url;
@property (readonly, strong) NSData *data;
@property (readonly) u64 fnv;
@property (readonly) NSInteger size;
@property (readonly) BOOL compressed;

- (void)writeToFile:(NSString *)path exception:(ExceptionWrapper *)ex;

@property (readonly, strong) NSImage *previewImage;
@property (readonly) time_t timeStamp;

@end
