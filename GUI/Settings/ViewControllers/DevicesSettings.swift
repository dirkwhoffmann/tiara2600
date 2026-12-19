// -----------------------------------------------------------------------------
// This file is part of Tiara2600
//
// Copyright (C) Dirk W. Hoffmann. www.dirkwhoffmann.de
// Licensed under the GNU General Public License v3
//
// See https://www.gnu.org for license information
// -----------------------------------------------------------------------------

class DevicesSettingsViewController: SettingsViewController {

    @IBOutlet weak var devSelector: NSSegmentedControl!
    
    // Property Box
    @IBOutlet weak var devInfoBox: NSBox!
    @IBOutlet weak var devInfoBoxTitle: NSTextField!
    @IBOutlet weak var devName: NSTextField!
    @IBOutlet weak var devType: NSTextField!
    @IBOutlet weak var devVersion: NSTextField!
    @IBOutlet weak var devVendorID: NSTextField!
    @IBOutlet weak var devProductID: NSTextField!
    @IBOutlet weak var devConnection: NSTextField!
    @IBOutlet weak var devMappingSource: NSTextField!
    @IBOutlet weak var devInstanceID: NSTextField!
    @IBOutlet weak var devGuid: NSTextField!
    @IBOutlet weak var devActivity: NSTextField!
    @IBOutlet weak var devActivity2: NSTextField!

    // Controller
    @IBOutlet weak var devImage: NSImageView!
    @IBOutlet weak var devEvent: NSTextField!
    @IBOutlet weak var devMapping: NSTextView!
    @IBOutlet weak var devMappingScrollView: NSScrollView!

    var selectedDev: GamePad? {
        if devSelector.indexOfSelectedItem == 0 {
            return controller!.gamePadManager.gamePads[3]
        } else {
            return controller!.gamePadManager.gamePads[4]
        }
    }

    var backend: GamepadBackend { return myAppDelegate.gamepads }

    // Translates SDL's controller family into a readable name
    func typeDescription(_ type: String) -> String {

        let names = [
            "xbox360": "Xbox 360", "xboxone": "Xbox One",
            "ps3": "PlayStation 3", "ps4": "PlayStation 4", "ps5": "PlayStation 5",
            "switchpro": "Switch Pro", "joyconleft": "Joy-Con (L)",
            "joyconright": "Joy-Con (R)", "joyconpair": "Joy-Con Pair",
            "gamecube": "GameCube", "standard": "Standard"
        ]
        return names[type] ?? (type.isEmpty ? "Generic" : type)
    }

    func mappingDescription(_ info: GamepadInfoProxy) -> String {

        if backend.overrides[info.guid] != nil { return "Custom" }
        return info.known ? "Built-in" : "Generic"
    }

    override func refresh() {

        guard isViewLoaded, controller != nil else { return }
                
        let pad = selectedDev

        func property(_ key: String) -> String {
            return pad?.property(key: key) ?? "-"
        }

        // Let us notify when the device is pulled
        pad?.notify = true

        // Device properties
        if let info = pad?.sdlInfo {

            devName.stringValue = info.name
            devType.stringValue = typeDescription(info.type)
            devVersion.stringValue = "\(info.productVersion)"
            devVendorID.stringValue = "\(info.vendorId)"
            devProductID.stringValue = "\(info.productId)"
            devConnection.stringValue = info.connection.isEmpty ? "-" : info.connection.capitalized
            devMappingSource.stringValue = mappingDescription(info)
            devInstanceID.stringValue = "\(info.padId)"
            devGuid.stringValue = info.guid

        } else {

            devName.stringValue = property(kIOHIDProductKey)
            devType.stringValue = pad?.isMouse == true ? "Mouse" : "-"
            devVersion.stringValue = property(kIOHIDVersionNumberKey)
            devVendorID.stringValue = property(kIOHIDVendorIDKey)
            devProductID.stringValue = property(kIOHIDProductIDKey)
            devConnection.stringValue = property(kIOHIDTransportKey)
            devMappingSource.stringValue = "-"
            devInstanceID.stringValue = "-"
            devGuid.stringValue = "-"
        }
        devGuid.toolTip = devGuid.stringValue

        // Controller mapping (shown with one assignment per line)
        devMapping.focusRingType = .none
        if let info = pad?.sdlInfo, devMapping.window?.firstResponder !== devMapping {
            devMapping.string = info.mapping.split(separator: ",").joined(separator: ",\n")
        }

        // Information messages
        if pad == nil {
            devInfoBoxTitle.stringValue = "Not connected"
            devInfoBoxTitle.textColor = .secondaryLabelColor
        } else if pad?.sdlId != nil && pad?.isKnown == false {
            devInfoBoxTitle.stringValue = "This device is not known to the emulator. It may or may not work."
            devInfoBoxTitle.textColor = .warningColor
        } else {
            devInfoBoxTitle.stringValue = ""
            devInfoBoxTitle.textColor = .secondaryLabelColor
        }

        // Hide some controls
        let hide = pad == nil || pad?.isMouse == true
        devImage.isHidden = hide
        devMappingScrollView.isHidden = hide
        devEvent.isHidden = hide
        devActivity.isHidden = hide
        devActivity2.isHidden = hide
    }

    override func refreshDeviceEvent(text: String) {

        guard isViewLoaded else { return }

        devEvent.stringValue = text
    }

    override func refreshDeviceEvents(events: [GamePadAction]) {

        guard isViewLoaded else { return }
            
        var activity = "", activity2 = ""
        
        func add(_ str: String) {
            if activity == "" { activity += str } else { activity2 += str }
        }
        
        if events.contains(.PULL_UP) { add(" Pull Up ") }
        if events.contains(.PULL_DOWN) { add(" Pull Down ") }
        if events.contains(.PULL_RIGHT) { add(" Pull Right ") }
        if events.contains(.PULL_LEFT) { add(" Pull Left ") }
        if events.contains(.PRESS_FIRE) { add(" Press Fire ") }
        if events.contains(.RELEASE_X) { add(" Release X Axis ") }
        if events.contains(.RELEASE_Y) { add(" Release Y Axis ") }
        if events.contains(.RELEASE_XY) { add(" Release Axis ") }
        if events.contains(.RELEASE_FIRE) { add(" Release Fire ") }
     
        devActivity.stringValue = activity
        devActivity2.stringValue = activity2
    }
    
    override func activate() {

        devEvent.stringValue = ""
        devActivity.stringValue = ""
        devActivity2.stringValue = ""
        super.activate()
    }

    override func viewWillDisappear() {

        super.viewWillDisappear()
        controller?.gamePadManager.gamePads[3]?.notify = false
        controller?.gamePadManager.gamePads[4]?.notify = false
    }
    
    //
    // Action methods (Misc)
    //
      
    @IBAction func selectDeviceAction(_ sender: Any!) {

        devEvent.stringValue = ""
        devActivity.stringValue = ""
        devActivity2.stringValue = ""
        refresh()
    }

    override func preset(tag: Int) {
                
        // Remove the user-defined mapping of the selected device
        if let id = selectedDev?.sdlId {
            backend.setMapping(id: id, mapping: "")
        }
        
        refresh()
    }

    override func save() {

        pref.saveDevicesUserDefaults()
        backend.save()
    }
}

extension DevicesSettingsViewController: NSTextViewDelegate {

    func textDidChange(_ notification: Notification) {

        if let textView = notification.object as? NSTextView, let id = selectedDev?.sdlId {

            // Join the lines to a single mapping string
            var mapping = textView.string.components(separatedBy: .newlines).joined()
            mapping = mapping.trimmingCharacters(in: .whitespaces)

            // Register the mapping as an override (takes effect immediately)
            backend.setMapping(id: id, mapping: mapping)
            refresh()
        }
    }
}
