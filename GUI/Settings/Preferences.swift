// -----------------------------------------------------------------------------
// This file is part of Tiara2600
//
// Copyright (C) Dirk W. Hoffmann. www.dirkwhoffmann.de
// Licensed under the GNU General Public License v3
//
// See https://www.gnu.org for license information
// -----------------------------------------------------------------------------

/* This class stores all emulator settings that belong to the application level.
 * There is a single object of this class stored in the application delegate.
 * The object is shared among all emulator instances.
 *
 * See class "Configuration" for instance specific settings.
 */

class Preferences {
        
    //
    // General
    //

    //
    // Captures
    //

    // Snapshots
    var snapshotCompressor = Compressor.LZ4
    var snapshotCompressorIntValue: Int {
        get { return Int(snapshotCompressor.rawValue) }
        set { snapshotCompressor = Compressor(rawValue: newValue) ?? snapshotCompressor }
    }
    var snapshotAutoDelete = true

    // Screenshots
    var screenshotFormat = NSBitmapImageRep.FileType.png
    var screenshotFormatIntValue: Int {
        get { return Int(screenshotFormat.rawValue) }
        set { screenshotFormat = NSBitmapImageRep.FileType(rawValue: UInt(newValue)) ?? screenshotFormat }
    }
    var screenshotSource = ScreenshotSource.emulator
    var screenshotSourceIntValue: Int {
        get { return screenshotSource.rawValue }
        set { screenshotSource = ScreenshotSource(rawValue: newValue) ?? screenshotSource }
    }
    var screenshotCutout = ScreenshotCutout.visible
    var screenshotCutoutIntValue: Int {
        get { return screenshotCutout.rawValue }
        set { screenshotCutout = ScreenshotCutout(rawValue: newValue) ?? screenshotCutout }
    }
    var screenshotWidth = 192 {
        didSet { screenshotWidth = min(max(screenshotWidth, 1), TextureSize.upscaled.width) }
    }
    var screenshotHeight = 228 {
        didSet { screenshotHeight = min(max(screenshotHeight, 1), TextureSize.upscaled.height) }
    }

    // Fullscreen
    var keepAspectRatio = false
    var exitOnEsc = false
    
    // Misc
    var ejectWithoutAsking = false
    var closeWithoutAsking = false
    var pauseInBackground = false

    //
    // Controls
    //
    
    // Emulation keys
    var keyMaps: [[MacKey: Int]] = [ [:], [:], [:] ]

    // Joystick
    var disconnectJoyKeys = false

    // Mouse
    var retainMouseKeyComb = 0
    var retainMouseWithKeys = false
    var retainMouseByClick = false
    var retainMouseByEntering = false
    var releaseMouseKeyComb = 0
    var releaseMouseWithKeys = false
    var releaseMouseByShaking = false
}
