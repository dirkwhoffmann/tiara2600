// -----------------------------------------------------------------------------
// This file is part of Tiara2600
//
// Copyright (C) Dirk W. Hoffmann. www.dirkwhoffmann.de
// Licensed under the GNU General Public License v3
//
// See https://www.gnu.org for license information
// -----------------------------------------------------------------------------

//
// Factory extensions
//

extension MediaFileProxy {

    static func makeWith(buffer: UnsafeRawPointer, length: Int, type: FileType) throws -> Self {

        let exc = ExceptionWrapper()
        let obj = make(withBuffer: buffer, length: length, type: type, exception: exc)
        if exc.fault != nil { throw AppError(exc) }
        return obj!
    }

    static func make(with data: Data, type: FileType) throws -> Self {

        let exc = ExceptionWrapper()
        let obj = make(with: data, type: type, exception: exc)
        if exc.fault != nil { throw AppError(exc) }
        return obj!
    }

    private static func make(with data: Data, type: FileType, exception: ExceptionWrapper) -> Self? {

        return data.withUnsafeBytes { uwbp -> Self? in

            return make(withBuffer: uwbp.baseAddress!, length: uwbp.count, type: type, exception: exception)
        }
    }

    static func make(with url: URL) throws -> Self {

        let exc = ExceptionWrapper()
        let obj = make(withFile: url.path, exception: exc)
        if exc.fault != nil { throw AppError(exc) }
        return obj!
    }

    static func make(with url: URL, type: FileType) throws -> Self {

        let exc = ExceptionWrapper()
        let obj = make(withFile: url.path, type: type, exception: exc)
        if exc.fault != nil { throw AppError(exc) }
        return obj!
    }
}

//
// Exception passing
//

extension EmulatorProxy {

    func launch() throws {

        let exception = ExceptionWrapper()
        launch(exception)
        if exception.fault != nil { throw AppError(exception) }
    }

    func launch(listener: MessageListener) throws {

        let exception = ExceptionWrapper()
        launch(listener, exception: exception)
        if exception.fault != nil { throw AppError(exception) }
    }

    func checkReady() throws {
        
        let exception = ExceptionWrapper()
        checkReady(exception)
        if exception.fault != nil { throw AppError(exception) }
    }

    func powerOnAsync() throws {
        
        let exception = ExceptionWrapper()
        power(onAsync: exception)
        if exception.fault != nil { throw AppError(exception) }
    }

    func runAsync() throws {
        
        let exception = ExceptionWrapper()
        runAsync(exception)
        if exception.fault != nil { throw AppError(exception) }
    }

    func exportConfig(url: URL) throws {

        let exception = ExceptionWrapper()
        exportConfig(url, exception: exception)
        if exception.fault != nil { throw AppError(exception) }
    }

    func flash(_ proxy: MediaFileProxy) throws {

        let exception = ExceptionWrapper()
        flash(proxy, exception: exception)
        if exception.fault != nil { throw AppError(exception) }
    }
}

extension AtariProxy {

    // Loads an RVM, which becomes the machine's RVM
    func loadVm(url: URL) throws {

        let exc = ExceptionWrapper()
        loadVm(url, exception: exc)
        if exc.fault != nil { throw AppError(exc) }
    }

    func removeSnapshot(uuid: String) throws {

        let exc = ExceptionWrapper()
        removeSnapshot(uuid, exception: exc)
        if exc.fault != nil { throw AppError(exc) }
    }

    // Stores an encoded image in the machine's RVM. Returns the screenshot's UUID.
    @discardableResult
    func saveScreenshot(data: Data, extension ext: String) throws -> String {

        let exc = ExceptionWrapper()
        let uuid = saveScreenshot(data, extension: ext, exception: exc)
        if exc.fault != nil { throw AppError(exc) }
        return uuid ?? ""
    }

    func removeScreenshot(uuid: String) throws {

        let exc = ExceptionWrapper()
        removeScreenshot(uuid, exception: exc)
        if exc.fault != nil { throw AppError(exc) }
    }
}

extension CartPortProxy {

    func attachCartridge(_ url: URL, reset: Bool) throws {

        let exception = ExceptionWrapper()
        attachCartridge(url, reset: reset, exception: exception)
        if exception.fault != nil { throw AppError(exception) }
    }
}

extension GuardsProxy {

    func set(at addr: Int) throws {

        let exception = ExceptionWrapper()
        setAt(addr, exception: exception)
        if exception.fault != nil { throw AppError(exception) }
    }

    func remove(nr: Int) throws {

        let exception = ExceptionWrapper()
        remove(nr, exception: exception)
        if exception.fault != nil { throw AppError(exception) }
    }

    func remove(at addr: Int) throws {

        let exception = ExceptionWrapper()
        remove(at: addr, exception: exception)
        if exception.fault != nil { throw AppError(exception) }
    }

    func replace(nr: Int, addr: Int) throws {

        let exception = ExceptionWrapper()
        replace(nr, addr: addr, exception: exception)
        if exception.fault != nil { throw AppError(exception) }
    }

    func enable(nr: Int) throws {

        let exception = ExceptionWrapper()
        enable(nr, exception: exception)
        if exception.fault != nil { throw AppError(exception) }
    }

    func enable(at addr: Int) throws {

        let exception = ExceptionWrapper()
        enable(at: addr, exception: exception)
        if exception.fault != nil { throw AppError(exception) }
    }

    func disable(nr: Int) throws {

        let exception = ExceptionWrapper()
        disable(nr, exception: exception)
        if exception.fault != nil { throw AppError(exception) }
    }

    func disable(at addr: Int) throws {

        let exception = ExceptionWrapper()
        disable(at: addr, exception: exception)
        if exception.fault != nil { throw AppError(exception) }
    }
}

extension MediaFileProxy {

    func writeToFile(url: URL) throws {
        
        let exception = ExceptionWrapper()
        write(toFile: url.path, exception: exception)
        if exception.fault != nil { throw AppError(exception) }
    }
}

//
// Other extensions
//

public extension EmulatorProxy {

    func image(data: UnsafeMutablePointer<UInt8>?, size: NSSize) -> NSImage {
        
        var bitmap = data
        let width = Int(size.width)
        let height = Int(size.height)
        
        let imageRep = NSBitmapImageRep(bitmapDataPlanes: &bitmap,
                                        pixelsWide: width,
                                        pixelsHigh: height,
                                        bitsPerSample: 8,
                                        samplesPerPixel: 4,
                                        hasAlpha: true,
                                        isPlanar: false,
                                        colorSpaceName: NSColorSpaceName.calibratedRGB,
                                        bytesPerRow: 4 * width,
                                        bitsPerPixel: 32)
        
        let image = NSImage(size: (imageRep?.size)!)
        image.addRepresentation(imageRep!)
        image.makeGlossy()
        
        return image
    }
}

@MainActor
extension RemoteManagerProxy {

    // A Wi-Fi symbol which reflects the server in the most notable state:
    // failed before pending, pending before connected, connected before off
    var icon: NSImage {

        let info = info
        let states = [ info.rshInfo, info.rpcInfo, info.promInfo,
                       info.mcpInfo ].map { $0.state }

        if states.contains(where: { $0 == .STOPPING || $0 == .INVALID }) {
            return Symbol.get(.serverFailed)
        }
        if states.contains(where: { $0 == .STARTING || $0 == .LISTENING }) {

            // Show a partially filled symbol
            return NSImage(systemSymbolName: "wifi", variableValue: 0.5,
                           accessibilityDescription: "Server listening")!
        }
        if states.contains(.CONNECTED) {
            return Symbol.get(.serverConnected)
        }
        return Symbol.get(.serverOff)
    }
}

extension RVMProxy {

    // Opens an existing RVM, refusing those of other platforms
    static func open(url: URL) throws -> RVMProxy {

        let exc = ExceptionWrapper()
        let result = RVMProxy.open(with: url, exception: exc)
        if exc.fault != nil { throw AppError(exc) }
        guard let rvm = result else { throw AppError(what: "Failed to open \(url.path).") }
        if !rvm.isAtari2600 { throw AppError(what: "\(url.lastPathComponent) does not contain an Atari 2600.") }
        return rvm
    }
}

extension RVMProxy {

    // The snapshots stored in the RVM, oldest first
    var snapshots: [RVMSnapshot] {

        var result: [RVMSnapshot] = []
        for nr in (0..<snapshotCount).reversed() {
            if let uuid = snapshotUuid(nr), let date = snapshotDate(nr), let url = snapshotUrl(nr) {
                result.append(RVMSnapshot(uuid: uuid, date: date, url: url, previewUrl: snapshotPreviewUrl(nr)))
            }
        }
        return result
    }

    // The screenshots stored in the RVM, oldest first
    var screenshots: [RVMScreenshot] {

        var result: [RVMScreenshot] = []
        for nr in (0..<screenshotCount).reversed() {
            if let uuid = screenshotUuid(nr), let date = screenshotDate(nr), let url = screenshotFileUrl(nr) {
                result.append(RVMScreenshot(uuid: uuid, date: date, url: url))
            }
        }
        return result
    }
}

//
// Helper types
//

// A screenshot stored in an RVM
struct RVMScreenshot {

    let uuid: String
    let date: Date
    let url: URL
}

// A snapshot stored in an RVM
struct RVMSnapshot {

    let uuid: String
    let date: Date
    let url: URL
    let previewUrl: URL?

    // Size of the snapshot file in bytes
    var size: Int { (try? url.resourceValues(forKeys: [.fileSizeKey]))?.fileSize ?? 0 }

    var previewImage: NSImage? { previewUrl.flatMap { NSImage(contentsOf: $0) } }
}

extension MediaFileProxy {

    func icon(protected: Bool = false) -> NSImage {
     
        switch type {
     
        case .CART:
            return NSImage(named: "cartridge")!
        
        default:
            fatalError()
        }
    }

    static func diskIcon(protected: Bool = false) -> NSImage {

        let name = "disk2" + (protected ? "_protected" : "")
        return NSImage(named: name)!
    }
}
