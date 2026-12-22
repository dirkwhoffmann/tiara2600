// -----------------------------------------------------------------------------
// This file is part of Tiara2600
//
// Copyright (C) Dirk W. Hoffmann. www.dirkwhoffmann.de
// Licensed under the GNU General Public License v3
//
// See https://www.gnu.org for license information
// -----------------------------------------------------------------------------

import Carbon.HIToolbox

//
// Proxy extensions
//

extension DefaultsProxy {

    func load(url: URL) throws {

        let exception = ExceptionWrapper()
        load(url, exception: exception)
        if exception.fault != nil { throw AppError(exception) }
    }

    func load() {

        loginfo(.defaults, "Loading user defaults")

        do {
            let folder = try URL.appSupportFolder()
            let path = folder.appendingPathComponent("tiara.ini")

            do {
                try load(url: path)
                loginfo(.defaults, "Successfully loaded user defaults from file \(path)")
            } catch {
                warn("Failed to load user defaults from file \(path)")
            }

        } catch {
            warn("Failed to access application support folder")
        }
    }

    func save(url: URL) throws {

        let exception = ExceptionWrapper()
        save(url, exception: exception)
        if exception.fault != nil { throw AppError(exception) }
    }

    func save() {

        loginfo(.defaults, "Saving user defaults")

        do {
            let folder = try URL.appSupportFolder()
            let path = folder.appendingPathComponent("tiara.ini")

            do {
                try save(url: path)
                loginfo(.defaults, "Successfully saved user defaults to file \(path)")
            } catch {
                warn("Failed to save user defaults file \(path)")
            }

        } catch {
            warn("Failed to access application support folder")
        }
    }

    func register(_ key: String, _ val: String) {
        register(key, value: val)
    }
    func register(_ key: String, _ val: Bool) {
        register(key, value: val ? "1" : "0")
    }
    func register(_ key: String, _ val: Int) {
        register(key, value: "\(val)")
    }
    func register(_ key: String, _ val: UInt) {
        register(key, value: "\(val)")
    }
    func register(_ key: String, _ val: Float) {
        register(key, value: "\(val)")
    }
    func register(_ key: String, _ val: Double) {
        register(key, value: "\(val)")
    }
    func remove(_ option: Opt, _ nr: Int) {
        remove(option, nr: nr)
    }
    func remove(_ option: Opt, _ nr: [Int]) {
        for n in nr { remove(option, nr: n) }
    }
    func set(_ key: String, _ val: String) {
        setKey(key, value: val)
    }
    func set(_ key: String, _ val: Bool) {
        setKey(key, value: val ? "1" : "0")
    }
    func set(_ key: String, _ val: Int) {
        setKey(key, value: "\(val)")
    }
    func set(_ key: String, _ val: UInt) {
        setKey(key, value: "\(val)")
    }
    func set(_ key: String, _ val: Float) {
        setKey(key, value: "\(val)")
    }
    func set(_ key: String, _ val: Double) {
        setKey(key, value: "\(val)")
    }
    func set(_ option: Opt, _ val: Int) {
        setOpt(option, value: val)
    }
    func set(_ option: Opt, _ val: Bool) {
        setOpt(option, value: val ? 1 : 0)
    }
    func set(_ option: Opt, _ nr: Int, _ val: Int) {
        setOpt(option, nr: nr, value: val)
    }
    func set(_ option: Opt, _ nr: Int, _ val: Bool) {
        setOpt(option, nr: nr, value: val ? 1 : 0)
    }
    func set(_ option: Opt, _ nr: [Int], _ val: Int) {
        for n in nr { setOpt(option, nr: n, value: val) }
    }
    func set(_ option: Opt, _ nr: [Int], _ val: Bool) {
        for n in nr { setOpt(option, nr: n, value: val ? 1 : 0) }
    }
    func get(_ option: Opt) -> Int {
        return getOpt(option)
    }
    func get(_ option: Opt, _ nr: Int) -> Int {
        return getOpt(option, nr: nr)
    }
    func string(_ key: String) -> String {
        return getString(key) ?? ""
    }
    func bool(_ key: String) -> Bool {
        return getInt(key) != 0
    }
    func int(_ key: String) -> Int {
        return getInt(key)
    }
    func float(_ key: String) -> Float {
        return (getString(key) as NSString).floatValue
    }
    func double(_ key: String) -> Double {
        return (getString(key) as NSString).doubleValue
    }

    func register<T: Encodable>(_ key: String, encodable item: T) {

        let jsonData = try? JSONEncoder().encode(item)
        let jsonString = jsonData?.base64EncodedString() ?? ""
        register(key, jsonString)
    }

    func encode<T: Encodable>(_ key: String, _ item: T) {

        let jsonData = try? JSONEncoder().encode(item)
        let jsonString = jsonData?.base64EncodedString() ?? ""
        set(key, jsonString)
    }

    func decode<T: Decodable>(_ key: String, _ item: inout T) {

        if let jsonString = getString(key) {

            if let data = Data(base64Encoded: jsonString) {

                if let decoded = try? JSONDecoder().decode(T.self, from: data) {
                    item = decoded
                } else {
                    warn("Failed to decode \(jsonString)")
                }
                return
            }
        }
        warn("Failed to decode jsonString")
    }
}

//
// Paths
//

extension UserDefaults {

    static func romUrl(name: String) -> URL? {

        let folder = try? URL.appSupportFolder("Roms")
        return folder?.appendingPathComponent(name)
    }

    static func romUrl(fingerprint: Int) -> URL? {

        return romUrl(name: String(format: "%08x", fingerprint) + ".rom")
    }

    static func mediaUrl(name: String) -> URL? {

        let folder = try? URL.appSupportFolder("Media")
        return folder?.appendingPathComponent(name)
    }

    static var basicRomUrl: URL? { return romUrl(name: "basic.bin") }
    static var charRomUrl: URL? { return romUrl(name: "char.bin") }
    static var kernalRomUrl: URL? { return romUrl(name: "kernal.bin") }
    static var vc1541RomUrl: URL? { return romUrl(name: "vc1541.bin") }
}

//
// User defaults (all)
//

extension DefaultsProxy {

    func registerUserDefaults() {

        loginfo(.defaults, "Registering user defaults")

        registerGeneralUserDefaults()
        registerCapturesUserDefaults()
        registerControlsUserDefaults()
        registerDevicesUserDefaults()

        registerHardwareUserDefaults()
        registerPeripheralsUserDefaults()
        registerPerformanceUserDefaults()
        registerAudioUserDefaults()
        registerVideoUserDefaults()
    }
}

extension Preferences {

    func applyUserDefaults() {

        loginfo(.defaults, "Applying user defaults")

        applyGeneralUserDefaults()
        applyCapturesUserDefaults()
        applyControlsUserDefaults()
        applyDevicesUserDefaults()
    }
}

extension Configuration {

    func applyUserDefaults() {

        loginfo(.defaults)

        applyHardwareUserDefaults()
        applyPeripheralsUserDefaults()
        applyPerformanceUserDefaults()
        applyAudioUserDefaults()
        applyVideoUserDefaults()
        applyServerUserDefaults()
    }
}

//
// User defaults (General)
//

struct Keys {
    
    struct Gen {
                
        // Fullscreen
        static let keepAspectRatio        = "General.FullscreenKeepAspectRatio"
        static let exitOnEsc              = "General.FullscreenExitOnEsc"

        // Miscellaneous
        static let ejectWithoutAsking     = "General.EjectWithoutAsking"
        static let closeWithoutAsking     = "General.CloseWithoutAsking"
        static let pauseInBackground      = "General.PauseInBackground"
        static let preventSleepWhileRunning = "General.PreventSleepWhileRunning"

        // Mouse
        static let mouseHotkey              = "General.MouseHotkey"
        static let retainMouseByPressing    = "General.RetainMouseByPressing"
        static let retainMouseByClick       = "General.RetainMouseByClick"
        static let retainMouseByDoubleClick = "General.RetainMouseByDoubleClick"
        static let releaseMouseByPressing   = "General.ReleaseMouseByPressing"
        static let releaseMouseByShaking    = "General.ReleaseMouseByShaking"
    }
}

extension DefaultsProxy {

    func registerGeneralUserDefaults() {

        loginfo(.defaults)

        // Fullscreen
        register(Keys.Gen.keepAspectRatio, false)
        register(Keys.Gen.exitOnEsc, true)

        // Misc
        register(Keys.Gen.ejectWithoutAsking, false)
        register(Keys.Gen.closeWithoutAsking, false)
        register(Keys.Gen.pauseInBackground, false)
        register(Keys.Gen.preventSleepWhileRunning, true)

        // Mouse
        register(Keys.Gen.mouseHotkey, 0)
        register(Keys.Gen.retainMouseByPressing, true)
        register(Keys.Gen.retainMouseByClick, true)
        register(Keys.Gen.retainMouseByDoubleClick, false)
        register(Keys.Gen.releaseMouseByPressing, true)
        register(Keys.Gen.releaseMouseByShaking, true)
    }

    func removeGeneralUserDefaults() {

        loginfo(.defaults)

        let keys = [ Keys.Gen.keepAspectRatio,
                     Keys.Gen.exitOnEsc,

                     Keys.Gen.ejectWithoutAsking,
                     Keys.Gen.closeWithoutAsking,
                     Keys.Gen.pauseInBackground,
                     Keys.Gen.preventSleepWhileRunning,

                     Keys.Gen.mouseHotkey,
                     Keys.Gen.retainMouseByPressing,
                     Keys.Gen.retainMouseByClick,
                     Keys.Gen.retainMouseByDoubleClick,
                     Keys.Gen.releaseMouseByPressing,
                     Keys.Gen.releaseMouseByShaking
        ]

        for key in keys { removeKey(key) }
    }
}

extension Preferences {

    func saveGeneralUserDefaults() {

        loginfo(.defaults)
        let defaults = EmulatorProxy.defaults!

        defaults.set(Keys.Gen.keepAspectRatio, keepAspectRatio)
        defaults.set(Keys.Gen.exitOnEsc, exitOnEsc)

        defaults.set(Keys.Gen.ejectWithoutAsking, ejectWithoutAsking)
        defaults.set(Keys.Gen.closeWithoutAsking, closeWithoutAsking)
        defaults.set(Keys.Gen.pauseInBackground, pauseInBackground)
        defaults.set(Keys.Gen.preventSleepWhileRunning, preventSleepWhileRunning)

        defaults.set(Keys.Gen.mouseHotkey, mouseHotkey)
        defaults.set(Keys.Gen.retainMouseByPressing, retainMouseByPressing)
        defaults.set(Keys.Gen.retainMouseByClick, retainMouseByClick)
        defaults.set(Keys.Gen.retainMouseByDoubleClick, retainMouseByDoubleClick)
        defaults.set(Keys.Gen.releaseMouseByPressing, releaseMouseByPressing)
        defaults.set(Keys.Gen.releaseMouseByShaking, releaseMouseByShaking)

        defaults.save()
    }

    func applyGeneralUserDefaults() {

        loginfo(.defaults)
        let defaults = EmulatorProxy.defaults!

        keepAspectRatio = defaults.bool(Keys.Gen.keepAspectRatio)
        exitOnEsc = defaults.bool(Keys.Gen.exitOnEsc)

        ejectWithoutAsking = defaults.bool(Keys.Gen.ejectWithoutAsking)
        closeWithoutAsking = defaults.bool(Keys.Gen.closeWithoutAsking)
        pauseInBackground = defaults.bool(Keys.Gen.pauseInBackground)
        preventSleepWhileRunning = defaults.bool(Keys.Gen.preventSleepWhileRunning)

        mouseHotkey = defaults.int(Keys.Gen.mouseHotkey)
        retainMouseByPressing = defaults.bool(Keys.Gen.retainMouseByPressing)
        retainMouseByClick = defaults.bool(Keys.Gen.retainMouseByClick)
        retainMouseByDoubleClick = defaults.bool(Keys.Gen.retainMouseByDoubleClick)
        releaseMouseByPressing = defaults.bool(Keys.Gen.releaseMouseByPressing)
        releaseMouseByShaking = defaults.bool(Keys.Gen.releaseMouseByShaking)
    }
}

//
// User defaults (Controls)
//

extension Keys {
    
    struct Con {
        
        // Emulation keys
        static let mouseKeyMap           = "Controls.MouseKeyMap"
        static let joyKeyMap1            = "Controls.JoyKeyMap1"
        static let joyKeyMap2            = "Controls.JoyKeyMap2"
        static let disconnectJoyKeys     = "Controls.DisconnectKeys"
        
    }
}

extension DefaultsProxy {

    func registerControlsUserDefaults() {

        loginfo(.defaults)

        let emptyMap: [MacKey: Int] = [:]

        let stdKeyMap1: [MacKey: Int] = [

            MacKey(keyCode: kVK_LeftArrow): GamePadAction.PULL_LEFT.rawValue,
            MacKey(keyCode: kVK_RightArrow): GamePadAction.PULL_RIGHT.rawValue,
            MacKey(keyCode: kVK_UpArrow): GamePadAction.PULL_UP.rawValue,
            MacKey(keyCode: kVK_DownArrow): GamePadAction.PULL_DOWN.rawValue,
            MacKey(keyCode: kVK_Space): GamePadAction.PRESS_FIRE.rawValue
        ]

        let stdKeyMap2 = [

            MacKey(keyCode: kVK_ANSI_S): GamePadAction.PULL_LEFT.rawValue,
            MacKey(keyCode: kVK_ANSI_D): GamePadAction.PULL_RIGHT.rawValue,
            MacKey(keyCode: kVK_ANSI_E): GamePadAction.PULL_UP.rawValue,
            MacKey(keyCode: kVK_ANSI_X): GamePadAction.PULL_DOWN.rawValue,
            MacKey(keyCode: kVK_ANSI_C): GamePadAction.PRESS_FIRE.rawValue
        ]

        // Emulation keys
        register(Keys.Con.mouseKeyMap, encodable: emptyMap)
        register(Keys.Con.joyKeyMap1, encodable: stdKeyMap1)
        register(Keys.Con.joyKeyMap2, encodable: stdKeyMap2)
        register(Keys.Con.disconnectJoyKeys, true)

    }

    func removeControlsUserDefaults() {

        loginfo(.defaults)

        let keys = [ Keys.Con.mouseKeyMap,
                     Keys.Con.joyKeyMap1,
                     Keys.Con.joyKeyMap2,
                     Keys.Con.disconnectJoyKeys ]

        for key in keys { removeKey(key) }
    }
}

extension Preferences {

    func saveControlsUserDefaults() {

        loginfo(.defaults)
        let defaults = EmulatorProxy.defaults!

        defaults.encode(Keys.Con.mouseKeyMap, keyMaps[0])
        defaults.encode(Keys.Con.joyKeyMap1, keyMaps[1])
        defaults.encode(Keys.Con.joyKeyMap2, keyMaps[2])
        defaults.set(Keys.Con.disconnectJoyKeys, disconnectJoyKeys)


        defaults.save()
    }

    func applyControlsUserDefaults() {

        loginfo(.defaults)
        let defaults = EmulatorProxy.defaults!

        defaults.decode(Keys.Con.mouseKeyMap, &keyMaps[0])
        defaults.decode(Keys.Con.joyKeyMap1, &keyMaps[1])
        defaults.decode(Keys.Con.joyKeyMap2, &keyMaps[2])
        disconnectJoyKeys = defaults.bool(Keys.Con.disconnectJoyKeys)

    }
}

//
// User defaults (Devices)
//

extension Keys {
    
    struct Dev {

        static let mappings           = "Devices.Mappings"
    }
}

extension DefaultsProxy {

    func registerDevicesUserDefaults() {

    }

    func removeDevicesUserDefaults() {

    }
}

extension Preferences {

    func saveDevicesUserDefaults() {

        loginfo(.defaults)
        let defaults = EmulatorProxy.defaults!

        defaults.save()
    }

    func applyDevicesUserDefaults() {

        loginfo(.defaults)
    }
}

//
// Roms
//

extension Configuration {

}

//
// User defaults (Hardware)
//

extension DefaultsProxy {

    func registerHardwareUserDefaults() {

        loginfo(.defaults)
        // No GUI-only items in this sections
    }

    func removeHardwareUserDefaults() {

        loginfo(.defaults)

        remove(.TIA_REVISION)
        remove(.TIA_AUTO_DETECT)
        remove(.MEM_INIT_PATTERN)
    }
}

extension Configuration {

    func saveHardwareUserDefaults() {

        loginfo(.defaults)

        if let emu = emu {

            emu.suspend()

            let defaults = EmulatorProxy.defaults!

            defaults.set(.TIA_REVISION, tiaRevision)

            defaults.set(.MEM_INIT_PATTERN, ramPattern)

            defaults.save()

            emu.resume()
        }
    }

    func applyHardwareUserDefaults() {

        loginfo(.defaults)

        if let emu = emu {

            emu.suspend()

            let defaults = EmulatorProxy.defaults!

            tiaRevision = defaults.get(.TIA_REVISION)
            ramPattern = defaults.get(.MEM_INIT_PATTERN)

            emu.resume()
        }
    }
}

//
// User defaults (Peripherals)
//

extension Keys {
    
    struct Per {

        // Ports
        static let gameDevice1      = "Peripherals.ControlPort1"
        static let gameDevice2      = "Peripherals.ControlPort2"
    }
}

extension DefaultsProxy {

    func registerPeripheralsUserDefaults() {

        loginfo(.defaults)

        // Port assignments
        register(Keys.Per.gameDevice1, -1)
        register(Keys.Per.gameDevice2, -1)
    }

    func removePeripheralsUserDefaults() {

        loginfo(.defaults)

        removeKey(Keys.Per.gameDevice1)
        removeKey(Keys.Per.gameDevice2)
    }
}

extension Configuration {

    func savePeripheralsUserDefaults() {

        loginfo(.defaults)

        if let emu = emu {

            emu.suspend()

            let defaults = EmulatorProxy.defaults!

            defaults.set(Keys.Per.gameDevice1, gameDevice1)
            defaults.set(Keys.Per.gameDevice2, gameDevice2)

            defaults.save()

            emu.resume()
        }
    }

    func applyPeripheralsUserDefaults() {

        loginfo(.defaults)

        if let emu = emu {

            emu.suspend()

            let defaults = EmulatorProxy.defaults!

            gameDevice1 = defaults.int(Keys.Per.gameDevice1)
            gameDevice2 = defaults.int(Keys.Per.gameDevice2)

            emu.resume()
        }
    }
}

//
// User defaults (Performance)
//

extension DefaultsProxy {

    func registerPerformanceUserDefaults() {

        loginfo(.defaults)
        // No GUI related items in this sections
    }

    func removePerformanceUserDefaults() {

        loginfo(.defaults)

        remove(.ATARI_WARP_MODE)
        remove(.ATARI_SPEED_BOOST)
        remove(.ATARI_VSYNC)
        remove(.ATARI_RUN_AHEAD)
        remove(.TIA_COLLISIONS)
    }
}

extension Configuration {

    func savePerformanceUserDefaults() {

        loginfo(.defaults)

        if let emu = emu {

            emu.suspend()

            let defaults = EmulatorProxy.defaults!

            defaults.set(.ATARI_WARP_MODE, warpMode)
            defaults.set(.ATARI_SPEED_BOOST, speedBoost)
            defaults.set(.ATARI_VSYNC, vsync)
            defaults.set(.ATARI_RUN_AHEAD, runAhead)

            defaults.save()

            emu.resume()
        }
    }

    func applyPerformanceUserDefaults() {

        loginfo(.defaults)

        if let emu = emu {

            emu.suspend()

            let defaults = EmulatorProxy.defaults!

            warpMode = defaults.get(.ATARI_WARP_MODE)
            speedBoost = defaults.get(.ATARI_SPEED_BOOST)
            vsync = defaults.get(.ATARI_VSYNC) != 0
            runAhead = defaults.get(.ATARI_RUN_AHEAD)
            tiaCollisions = defaults.get(.TIA_COLLISIONS)
            
            emu.resume()
        }
    }
}

//
// User defaults (Audio)
//

extension DefaultsProxy {

    func registerAudioUserDefaults() {

        loginfo(.defaults)
        // No GUI related items in this sections
    }

    func removeAudioUserDefaults() {

        loginfo(.defaults)

        remove(.AUD_VOL0)
        remove(.AUD_VOL1)
        remove(.AUD_PAN0)
        remove(.AUD_PAN1)
        remove(.AUD_VOL_L)
        remove(.AUD_VOL_R)
    }
}

extension Configuration {

    func saveAudioUserDefaults() {

        loginfo(.defaults)

        if let emu = emu {

            emu.suspend()

            let defaults = EmulatorProxy.defaults!

            defaults.set(.AUD_VOL0, vol0)
            defaults.set(.AUD_VOL1, vol1)
            defaults.set(.AUD_PAN0, pan0)
            defaults.set(.AUD_PAN1, pan1)
            defaults.set(.AUD_VOL_L, volL)
            defaults.set(.AUD_VOL_R, volR)
            defaults.save()

            emu.resume()
        }
    }

    func applyAudioUserDefaults() {

        loginfo(.defaults)

        if let emu = emu {

            emu.suspend()

            let defaults = EmulatorProxy.defaults!

            vol0 = defaults.get(.AUD_VOL0)
            vol1 = defaults.get(.AUD_VOL1)

            pan0 = defaults.get(.AUD_PAN0)
            pan1 = defaults.get(.AUD_PAN1)

            volL = defaults.get(.AUD_VOL_L)
            volR = defaults.get(.AUD_VOL_R)

            emu.resume()
        }
    }
}

//
// User defaults (Video)
//

extension DefaultsProxy {

    func registerVideoUserDefaults() {

        loginfo(.defaults)
        // No GUI related keys in this category
    }

    func removeVideoUserDefaults() {

        loginfo(.defaults)

        removeColorUserDefaults()
        removeGeometryUserDefaults()
        removeShaderUserDefaults()
    }

    func removeColorUserDefaults() {

        loginfo(.defaults)

        remove(.MON_PALETTE)
        remove(.MON_BRIGHTNESS)
        remove(.MON_CONTRAST)
        remove(.MON_SATURATION)
    }

    func removeGeometryUserDefaults() {

        loginfo(.defaults)

        remove(.MON_HCENTER)
        remove(.MON_VCENTER)
        remove(.MON_HZOOM)
        remove(.MON_VZOOM)
    }

    func removeShaderUserDefaults() {

        loginfo(.defaults)

        remove(.MON_UPSCALER)
        remove(.MON_BLUR)
        remove(.MON_BLUR_RADIUS)
        remove(.MON_BLOOM)
        remove(.MON_BLOOM_RADIUS)
        remove(.MON_BLOOM_BRIGHTNESS)
        remove(.MON_BLOOM_WEIGHT)
        remove(.MON_DOTMASK)
        remove(.MON_DOTMASK_BRIGHTNESS)
        remove(.MON_SCANLINES)
        remove(.MON_SCANLINE_BRIGHTNESS)
        remove(.MON_SCANLINE_WEIGHT)
        remove(.MON_DISALIGNMENT)
        remove(.MON_DISALIGNMENT_H)
        remove(.MON_DISALIGNMENT_V)
    }
}

extension Configuration {

    func saveVideoUserDefaults() {

        loginfo(.defaults)

        saveColorUserDefaults()
        saveGeometryUserDefaults()
        saveShaderUserDefaults()
    }

    func saveColorUserDefaults() {

        loginfo(.defaults)

        if let emu = emu {

            emu.suspend()

            let defaults = EmulatorProxy.defaults!
            defaults.set(.MON_PALETTE, palette)
            defaults.set(.MON_BRIGHTNESS, brightness)
            defaults.set(.MON_CONTRAST, contrast)
            defaults.set(.MON_SATURATION, saturation)
            defaults.save()

            emu.resume()
        }
    }

    func saveGeometryUserDefaults() {

        loginfo(.defaults)

        if let emu = emu {

            emu.suspend()

            let defaults = EmulatorProxy.defaults!
            defaults.set(.MON_HCENTER, hCenter)
            defaults.set(.MON_VCENTER, vCenter)
            defaults.set(.MON_HZOOM, hZoom)
            defaults.set(.MON_VZOOM, vZoom)
            defaults.save()

            emu.resume()
        }
    }

    func saveShaderUserDefaults() {

        loginfo(.defaults)

        if let emu = emu {

            emu.suspend()

            let defaults = EmulatorProxy.defaults!
            defaults.set(.MON_UPSCALER, upscaler)
            defaults.set(.MON_BLUR, blur)
            defaults.set(.MON_BLUR_RADIUS, blurRadius)
            defaults.set(.MON_BLOOM, bloom)
            defaults.set(.MON_BLOOM_RADIUS, bloomRadius)
            defaults.set(.MON_BLOOM_BRIGHTNESS, bloomBrightness)
            defaults.set(.MON_BLOOM_WEIGHT, bloomWeight)
            defaults.set(.MON_DOTMASK, dotMask)
            defaults.set(.MON_DOTMASK_BRIGHTNESS, dotMaskBrightness)
            defaults.set(.MON_SCANLINES, scanlines)
            defaults.set(.MON_SCANLINE_BRIGHTNESS, scanlineBrightness)
            defaults.set(.MON_SCANLINE_WEIGHT, scanlineWeight)
            defaults.set(.MON_DISALIGNMENT, disalignment)
            defaults.set(.MON_DISALIGNMENT_H, disalignmentH)
            defaults.set(.MON_DISALIGNMENT_V, disalignmentV)
            defaults.save()

            emu.resume()
        }
    }

    func applyVideoUserDefaults() {

        loginfo(.defaults)

        applyColorUserDefaults()
        applyGeometryUserDefaults()
        applyShaderUserDefaults()
    }

    func applyColorUserDefaults() {

        loginfo(.defaults)

        if let emu = emu {

            emu.suspend()

            let defaults = EmulatorProxy.defaults!
            palette = defaults.get(.MON_PALETTE)
            brightness = defaults.get(.MON_BRIGHTNESS)
            contrast = defaults.get(.MON_CONTRAST)
            saturation = defaults.get(.MON_SATURATION)

            emu.resume()
        }
    }

    func applyGeometryUserDefaults() {

        loginfo(.defaults)

        if let emu = emu {

            emu.suspend()

            let defaults = EmulatorProxy.defaults!

            hCenter = defaults.get(.MON_HCENTER)
            vCenter = defaults.get(.MON_VCENTER)
            hZoom = defaults.get(.MON_HZOOM)
            vZoom = defaults.get(.MON_VZOOM)

            emu.resume()
        }
    }

    func applyShaderUserDefaults() {

        loginfo(.defaults)

        if let emu = emu {

            emu.suspend()

            let defaults = EmulatorProxy.defaults!

            upscaler = defaults.get(.MON_UPSCALER)
            blur = defaults.get(.MON_BLUR)
            blurRadius = defaults.get(.MON_BLUR_RADIUS)
            bloom = defaults.get(.MON_BLOOM)
            bloomRadius = defaults.get(.MON_BLOOM_RADIUS)
            bloomBrightness = defaults.get(.MON_BLOOM_BRIGHTNESS)
            bloomWeight = defaults.get(.MON_BLOOM_WEIGHT)
            dotMask = defaults.get(.MON_DOTMASK)
            dotMaskBrightness = defaults.get(.MON_DOTMASK_BRIGHTNESS)
            scanlines = defaults.get(.MON_SCANLINES)
            scanlineBrightness = defaults.get(.MON_SCANLINE_BRIGHTNESS)
            scanlineWeight = defaults.get(.MON_SCANLINE_WEIGHT)
            disalignment = defaults.get(.MON_DISALIGNMENT)
            disalignmentH = defaults.get(.MON_DISALIGNMENT_H)
            disalignmentV = defaults.get(.MON_DISALIGNMENT_V)

            emu.resume()
        }
    }
}

//
// User defaults (Servers)
//

@MainActor
extension DefaultsProxy {

    func removeServerUserDefaults() {

        loginfo(.defaults)

        remove(.SRV_ENABLE, [0, 1, 2, 3])
        remove(.SRV_TRANSPORT, [0, 1, 2, 3])
        remove(.SRV_PORT, [0, 1, 2, 3])
    }
}

@MainActor
extension Configuration {

    private var servers: [ServerType] { [.RSH, .RPC, .PROM, .MCP] }

    func saveServerUserDefaults() {

        loginfo(.defaults)

        if let emu = emu {

            emu.suspend()

            let defaults = EmulatorProxy.defaults!

            for server in servers {

                defaults.set(.SRV_ENABLE, server.rawValue, serverEnable(server))
                defaults.set(.SRV_TRANSPORT, server.rawValue, serverTransport(server))
                defaults.set(.SRV_PORT, server.rawValue, serverPort(server))
            }

            defaults.save()

            emu.resume()
        }
    }

    func applyServerUserDefaults() {

        loginfo(.defaults)

        if let emu = emu {

            emu.suspend()

            let defaults = EmulatorProxy.defaults!

            for server in servers {

                // Set up transport and port first, as enabling starts the server
                setServerTransport(server, defaults.get(.SRV_TRANSPORT, server.rawValue))
                setServerPort(server, defaults.get(.SRV_PORT, server.rawValue))
                setServerEnable(server, defaults.get(.SRV_ENABLE, server.rawValue) != 0)
            }

            emu.resume()
        }
    }
}

//
// User defaults (Captures)
//

extension Keys {
    
    struct Cap {
        
        // Snapshots
        static let snapshotCompressor     = "Cap.SnapshotCompressor"
        static let snapshotAutoDelete     = "Cap.SnapshotAutoDelete"
        
        // Screenshots
        static let screenshotFormat       = "Cap.ScreenshotFormat"
        static let screenshotSource       = "Cap.ScreenshotSource"
        static let screenshotCutout       = "Cap.ScreenshotCutout"
        static let screenshotWidth        = "Cap.ScreenshotWidth"
        static let screenshotHeight       = "Cap.ScreenshotHeight"
    }
}

extension DefaultsProxy {
    
    func registerCapturesUserDefaults() {
        
        loginfo(.defaults)
        
        // Snapshots
        register(Keys.Cap.snapshotCompressor, Compressor.LZ4.rawValue)
        register(Keys.Cap.snapshotAutoDelete, true)
        
        // Screenshots
        register(Keys.Cap.screenshotFormat, NSBitmapImageRep.FileType.png.rawValue)
        register(Keys.Cap.screenshotSource, 0)
        register(Keys.Cap.screenshotCutout, 0)
        register(Keys.Cap.screenshotWidth, 192)
        register(Keys.Cap.screenshotHeight, 228)
    }
    
    func removeCapturesUserDefaults() {
        
        loginfo(.defaults)
        
        let keys = [ Keys.Cap.snapshotCompressor,
                     Keys.Cap.snapshotAutoDelete,
                     
                     Keys.Cap.screenshotFormat,
                     Keys.Cap.screenshotSource,
                     Keys.Cap.screenshotCutout,
                     Keys.Cap.screenshotWidth,
                     Keys.Cap.screenshotHeight
        ]
        
        for key in keys { removeKey(key) }
    }
}

extension Preferences {
    
    func saveCapturesUserDefaults() {
        
        loginfo(.defaults)
        let defaults = EmulatorProxy.defaults!
        
        defaults.set(Keys.Cap.snapshotCompressor, snapshotCompressorIntValue)
        defaults.set(Keys.Cap.snapshotAutoDelete, snapshotAutoDelete)
        
        defaults.set(Keys.Cap.screenshotFormat, screenshotFormatIntValue)
        defaults.set(Keys.Cap.screenshotSource, screenshotSourceIntValue)
        defaults.set(Keys.Cap.screenshotCutout, screenshotCutoutIntValue)
        defaults.set(Keys.Cap.screenshotWidth, screenshotWidth)
        defaults.set(Keys.Cap.screenshotHeight, screenshotHeight)
        
        defaults.save()
    }
    
    func applyCapturesUserDefaults() {
        
        loginfo(.defaults)
        let defaults = EmulatorProxy.defaults!
        
        snapshotCompressorIntValue = defaults.int(Keys.Cap.snapshotCompressor)
        snapshotAutoDelete = defaults.bool(Keys.Cap.snapshotAutoDelete)
        
        screenshotFormatIntValue = defaults.int(Keys.Cap.screenshotFormat)
        screenshotSourceIntValue = defaults.int(Keys.Cap.screenshotSource)
        screenshotCutoutIntValue = defaults.int(Keys.Cap.screenshotCutout)
        screenshotWidth = defaults.int(Keys.Cap.screenshotWidth)
        screenshotHeight = defaults.int(Keys.Cap.screenshotHeight)
    }
}
