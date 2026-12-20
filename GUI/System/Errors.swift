// -----------------------------------------------------------------------------
// This file is part of Tiara2600
//
// Copyright (C) Dirk W. Hoffmann. www.dirkwhoffmann.de
// Licensed under the GNU General Public License v3
//
// See https://www.gnu.org for license information
// -----------------------------------------------------------------------------

//
// Logging / Debugging
//

public func log(_ enable: Int, _ msg: String = "",
                path: String = #file, function: String = #function, line: Int = #line) {

    if enable > 0 {

        if let file = URL(string: path)?.deletingPathExtension().lastPathComponent {
            if msg == "" {
                print("\(file).\(line)::\(function)")
            } else {
                print("\(file).\(line)::\(function): \(msg)")
            }
        }
    }
}

public func loginfo(_ enable: Int, _ msg: String = "",
                  path: String = #file, function: String = #function, line: Int = #line) {

    if !tiara.releaseBuild { log(enable, msg, path: path, function: function, line: line) }
}

public func warn(_ msg: String = "",
                 path: String = #file, function: String = #function, line: Int = #line) {

    log(1, "Warning: " + msg, path: path, function: function, line: line)
}

//
// Errors
//

final class AppError: Error {

    let errorCode: Int
    let key: String
    let what: String

    init(_ exception: ExceptionWrapper) {

        self.errorCode = exception.fault?.intValue ?? 0
        self.key = exception.key
        self.what = exception.what
    }

    init(_ errorCode: Int = 0, key: String = "", what: String = "") {

        self.errorCode = errorCode
        self.key = key
        self.what = what
    }
}

extension NSError {

    convenience init(error: AppError) {

        self.init(domain: "Tiara",
                  code: error.errorCode,
                  userInfo: [NSLocalizedRecoverySuggestionErrorKey: error.what])
    }
}

//
// Failures
//

enum Failure {

    case cantAttach
    case cantDecode
    case cantExport(url: URL)
    case cantInsert
    case cantInsertTape
    case cantOpen(url: URL)
    case cantRestore
    case cantRun
    case cantSaveRoms
    case noMetalSupport
    case unknown

    var alertStyle: NSAlert.Style {

        switch self {

        case .noMetalSupport: return .critical

        default: return .warning
        }
    }

    var icon: NSImage? {

        switch self {

        case .noMetalSupport: return NSImage(named: "metal")!

        default: return nil
        }
    }

    var buttonTitle: String {

        switch self {

        case .noMetalSupport: return "Exit"

        default: return "OK"
        }
    }

    var description: String {

        switch self {

        case .cantAttach:
            return "Failed to attach cartridge."

        case .cantDecode:
            return "Unable to decode the file system."

        case let .cantExport(url: url):
            return "Cannot export disk to file \"\(url.path)\"."

        case .cantInsert:
            return "Failed to insert disk."

        case .cantInsertTape:
            return "Failed to insert tape."

        case let .cantOpen(url):
            return "\"\(url.lastPathComponent)\" can't be opened."

        case .cantRestore:
            return "Failed to restore snapshot."

        case .cantRun:
            return "Configuration error"

        case .cantSaveRoms:
            return "Failed to save Roms."

        case .noMetalSupport:
            return "No suitable GPU hardware found."

        default:
            return ""
        }
    }

    var explanation: String {

        switch self {

        case .noMetalSupport: return
            "The emulator can only run on machines supporting the Metal graphics " +
            "technology (2012 models and above)."

        default:
            return ""
        }
    }
}

//
// Alerts
//

extension NSAlert {

    @discardableResult
    func runSheet(for window: NSWindow, async: Bool = false) -> NSApplication.ModalResponse {

        if async {

            beginSheetModal(for: window)
            return .OK

        } else {

            beginSheetModal(for: window, completionHandler: NSApp.stopModal(withCode:))
            return NSApp.runModal(for: window)
        }
    }
}

extension MyDocument {

    func showAlert(_ failure: Failure, what: String? = nil,
                   async: Bool = false, window: NSWindow? = nil) {

        let alert = NSAlert()
        alert.alertStyle = failure.alertStyle
        alert.icon = failure.icon
        alert.messageText = failure.description
        alert.informativeText = what ?? failure.explanation
        alert.addButton(withTitle: failure.buttonTitle)

        if let window = window {
            alert.runSheet(for: window, async: async)
        } else if let window = windowForSheet {
            alert.runSheet(for: window, async: async)
        } else {
            alert.runModal()
        }
    }

    func showAlert(_ failure: Failure, error: Error,
                   async: Bool = false, window: NSWindow? = nil) {

        if let error = error as? AppError {
            showAlert(failure, what: error.what, async:
                        async, window: window)
        } else {
            showAlert(failure, what: error.localizedDescription,
                      async: async, window: window)
        }
    }
}

extension MyController {

    func showAlert(_ failure: Failure, what: String? = nil,
                   async: Bool = false, window: NSWindow? = nil) {

        mydocument.showAlert(failure, what: what, async: async, window: window)
    }

    func showAlert(_ failure: Failure, error: Error,
                   async: Bool = false, window: NSWindow? = nil) {

        mydocument.showAlert(failure, error: error, async: async, window: window)
    }
}

//
// Alert dialogs
//

extension MyDocument {

    func showMultipleFilesAlert(msg1: String, msg2: String) {

        let alert = NSAlert()
        alert.alertStyle = .informational
        alert.messageText = msg1
        alert.informativeText = msg1
        alert.addButton(withTitle: "OK")

        alert.runSheet(for: windowForSheet!)
    }

    func showIsUnsavedAlert(msg: String, icon: String) -> NSApplication.ModalResponse {

        let alert = NSAlert()
        alert.alertStyle = .warning
        alert.icon = NSImage(named: icon)
        alert.messageText = msg
        alert.informativeText = "Your changes will be lost if you proceed."
        alert.addButton(withTitle: "Proceed")
        alert.addButton(withTitle: "Cancel")

        return alert.runSheet(for: windowForSheet!)
    }

    func askToPowerOff() -> Bool {

        if emu?.poweredOn == true {

            let alert = NSAlert()

            alert.alertStyle = .informational
            alert.icon = NSImage(named: "powerSwitch")
            alert.messageText = "The emulator must be powered off to perform this operation."
            alert.informativeText = "Your changes will be lost if you proceed."
            alert.addButton(withTitle: "Proceed")
            alert.addButton(withTitle: "Cancel")

            if alert.runSheet(for: windowForSheet!) == .alertFirstButtonReturn {
                emu!.powerOffAsync()
            } else {
                return false
            }
        }
        return true
    }
}

extension MyController {

    func showMultipleFilesAlert(msg1: String, msg2: String) {
        mydocument.showMultipleFilesAlert(msg1: msg1, msg2: msg2)
    }

    func askToPowerOff() -> Bool {
        return mydocument.askToPowerOff()
    }
}

extension MediaManager {

    func showMultipleFilesAlert(msg1: String, msg2: String) {
        document.showMultipleFilesAlert(msg1: msg1, msg2: msg2)
    }
}
