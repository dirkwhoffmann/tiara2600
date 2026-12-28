// -----------------------------------------------------------------------------
// This file is part of Tiara2600
//
// Copyright (C) Dirk W. Hoffmann. www.dirkwhoffmann.de
// Licensed under the GNU General Public License v3
//
// See https://www.gnu.org for license information
// -----------------------------------------------------------------------------

@MainActor
class MediaManager {

    struct Option: OptionSet {

        let rawValue: Int

        static let force       = Option(rawValue: 1 << 0)
        static let remember    = Option(rawValue: 1 << 1)
        static let protect     = Option(rawValue: 1 << 2)
        static let reset       = Option(rawValue: 1 << 3)
        static let autostart   = Option(rawValue: 1 << 4)
    }

    // References to other objects
    var document: MyDocument!
    var emu: EmulatorProxy? { return document.emu }
    var controller: MyController { return document.parent }
    var console: Console { return controller.renderer.console }

    // Shared list of recently attached cartridges
    static var attachedCartridges = UserDefaults.standard.recentFiles("Recent.Cartridges") {
        didSet { UserDefaults.standard.setRecentFiles(attachedCartridges, "Recent.Cartridges") }
    }

    //
    // Initializing
    //

    init(with document: MyDocument) {

        loginfo(.lifetime, "Creating media manager")
        self.document = document
    }

    //
    // Handling lists of recently used URLs
    //

    static func noteRecentlyUsedURL(_ url: URL, to list: inout [URL], size: Int) {

        // Move the item to the beginning if it is already in the list
        list.removeAll { $0 == url }
        list.insert(url, at: 0)

        // Shorten the list if it is too large
        if list.count > size { list.removeLast(list.count - size) }
    }

    static func getRecentlyUsedURL(_ pos: Int, from list: [URL]) -> URL? {
        return (pos < list.count) ? list[pos] : nil
    }

    // Import URLs (shared among all emulator instances and drives)

    static func noteNewRecentlyAtachedCartridgeURL(_ url: URL) {
        noteRecentlyUsedURL(url, to: &attachedCartridges, size: 10)
    }

    static func getRecentlyAtachedCartridgeURL(_ pos: Int) -> URL? {
        return getRecentlyUsedURL(pos, from: attachedCartridges)
    }

    //
    // Loading media files
    //

    func createFileProxy(from url: URL, allowedTypes: [FileType]) throws -> MediaFileProxy {

        loginfo(.media, "Reading file \(url.lastPathComponent)")

        // If the provided URL points to a gz file, decompress it first
        let newUrl = url.unpacked(maxSize: 2048 * 1024)

        // Iterate through all allowed file types
        for type in allowedTypes {

            do {
                switch type {

                case .SCRIPT:
                    return try MediaFileProxy.make(with: newUrl, type: .SCRIPT)

                case .CART:
                    return try MediaFileProxy.make(with: newUrl, type: .CART)

                default:
                    fatalError()
                }

            } catch let error as AppError {
                if error.key != "FILE_TYPE_MISMATCH" {
                    throw error
                }
            }
        }

        // None of the allowed types matched the file
        throw AppError(key: "FILE_TYPE_MISMATCH",
                       what: "The type of this file is not known to the emulator.")
    }

    //
    // Importing media files
    //

    /* Attaches the cartridge the user has dropped or selected. If it is an
     * archive or a folder, the user is asked if it contains several cartridges.
     * The recently used list remembers the archive.
     */
    func open(cartridge url: URL, options: [Option] = [.remember],
              completion: @escaping @MainActor () -> Void = { }) {

        MediaArchive.open(url, suffixes: URL.cartridgeSuffixes, window: controller.window) { file in

            // Unpacked files vanish after use
            try self.addMedia(url: file.url, allowedTypes: [.CART], options: file.isTemporary ? [] : options)
            if file.isTemporary && options.contains(.remember) { MediaManager.noteNewRecentlyAtachedCartridgeURL(file.origin) }
            completion()

        } failure: { self.controller.showAlert(.cantAttach, error: $0, async: true) }
    }

    func addMedia(url: URL,
                  allowedTypes types: [FileType] = FileType.all,
                  options: [Option] = [.remember]) throws {

        loginfo(.media, "url = \(url) types = \(types)")

        // Read file
        let file = try createFileProxy(from: url, allowedTypes: types)

        // Remember the URL if requested
        if options.contains(.remember) {

            switch file.type {

            case .CART:
                MediaManager.noteNewRecentlyAtachedCartridgeURL(url)

            default:
                break
            }
        }

        // Process file
        try addMedia(proxy: file, options: options)
    }

    func addMedia(proxy: MediaFileProxy,
                  options: [Option] = []) throws {

        if let emu = emu {

            switch proxy.type {

            case .CART:

                loginfo(.media, "CART")
                if let url = proxy.url { try emu.cartPort.attachCartridge(url, reset: true) }

            case .SCRIPT:

                loginfo(.media, "Script")
                console.runScript(script: proxy)

            default:
                break
            }
        }
    }

    //
    // Exporting
    //

    func export(file: MediaFileProxy, to url: URL) throws {

        try file.writeToFile(url: url)
    }
}
