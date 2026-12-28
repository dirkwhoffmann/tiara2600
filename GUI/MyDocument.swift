// -----------------------------------------------------------------------------
// This file is part of Tiara2600
//
// Copyright (C) Dirk W. Hoffmann. www.dirkwhoffmann.de
// Licensed under the GNU General Public License v3
//
// See https://www.gnu.org for license information
// -----------------------------------------------------------------------------

import UniformTypeIdentifiers

extension UTType {

    static let snapshot = UTType("de.dirkwhoffmann.retro.tiasnap")!
    static let retrosh = UTType("de.dirkwhoffmann.retro.retrosh")!
}

class MyDocument: NSDocument {

    var pref: Preferences { return myAppDelegate.pref }

    // The window controller for this document
    var parent: MyController { return windowControllers.first as! MyController }

    // Optional media URL provided on app launch
    var launchUrl: URL?

    // The media manager for this document
    var mm: MediaManager!

    // Gateway to the core emulator
    var emu: EmulatorProxy?

    // Snapshot storage
    private(set) var snapshots = ManagedArray<MediaFileProxy>(maxSize: 512 * 1024 * 1024)

    // Number of snapshots the user can take before the storage is full
    static let maxSnapshots = 16

    //
    // Initializing
    //
    
    override init() {

        loginfo(.lifetime)

        super.init()
        
        // Check for Metal support
        if MTLCreateSystemDefaultDevice() == nil {

            showAlert(.noMetalSupport)
            NSApp.terminate(self)
            return
        }
        
        // Create the media manager
        mm = MediaManager(with: self)

        // Register all GUI related user defaults
        EmulatorProxy.defaults.registerUserDefaults()

        // Load the user default settings
        EmulatorProxy.defaults.load()

        // Create an emulator instance
        emu = EmulatorProxy()
    }

    override open func makeWindowControllers() {
        
        loginfo(.lifetime)

        // Create the window controller
        let controller = MyController(windowNibName: "MyDocument")
        self.addWindowController(controller)
    }

    func shutDown() {

        loginfo(.shutdown, "Remove proxy...")

        emu!.kill()
        emu = nil

        loginfo(.shutdown, "Done")
    }

    //
    // Loading
    //

    override open func read(from url: URL, ofType typeName: String) throws {

        loginfo(.media)

        launchUrl = url
        /*
        do {
            try mm.addMedia(url: url, allowedTypes: FileType.draggable)

        } catch let error as AppError {

            throw NSError(error: error)
        }
        */
    }

    override open func revert(toContentsOf url: URL, ofType typeName: String) throws {

        loginfo(.media)

        do {
            try mm.addMedia(url: url, allowedTypes: [.SNAPSHOT])

        } catch let error as AppError {

            throw NSError(error: error)
        }
    }

    //
    // Saving
    //

    override func write(to url: URL, ofType typeName: String) throws {

        loginfo(.media)

        if typeName == UTType.snapshot.identifier {

            if let snapshot = MediaFileProxy.make(withTiara: emu) {

                do {
                    try snapshot.writeToFile(url: url)

                } catch let error as AppError {

                    throw NSError(error: error)
                }
            }
        }
    }
}
