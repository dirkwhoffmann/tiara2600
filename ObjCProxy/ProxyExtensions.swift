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

extension RemoteManagerProxy {

    var icon: NSImage? {

        var numConnected = 0, numListening = 0, numLaunching = 0, numErroneous = 0

        func count(_ info: RemoteServerInfo) {

            switch info.state {
            case .CONNECTED: numConnected += 1
            case .LISTENING: numListening += 1
            case .WAITING, .STARTING: numLaunching += 1
            case .INVALID: numErroneous += 1
            default: break
            }
        }

        let info = info
        count(info.rshInfo)
        count(info.rpcInfo)
        count(info.promInfo)
        count(info.mcpInfo)

        if numConnected > 0 {
            return NSImage(named: "srvConnectTemplate")!
        }
        if numListening > 0 {
            return NSImage(named: "srvListenTemplate")!
        }
        if numLaunching > 0 {
            return NSImage(named: "srvLaunchTemplate")!
        }
        if numErroneous > 0 {
            return NSImage(named: "srvErrorTemplate")!
        }

        return nil
    }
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
