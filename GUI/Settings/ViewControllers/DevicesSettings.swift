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
    @IBOutlet weak var devManufacturer: NSTextField!
    @IBOutlet weak var devProduct: NSTextField!
    @IBOutlet weak var devVersion: NSTextField!
    @IBOutlet weak var devVendorID: NSTextField!
    @IBOutlet weak var devProductID: NSTextField!
    @IBOutlet weak var devTransport: NSTextField!
    @IBOutlet weak var devUsage: NSTextField!
    @IBOutlet weak var devUsagePage: NSTextField!
    @IBOutlet weak var devLocationID: NSTextField!
    @IBOutlet weak var devUniqueID: NSTextField!
    @IBOutlet weak var devActivity: NSTextField!
    @IBOutlet weak var devActivity2: NSTextField!

    // Controller
    @IBOutlet weak var devImage: NSImageView!
    @IBOutlet weak var devLeftText: NSTextField!
    @IBOutlet weak var devRightText: NSTextField!
    @IBOutlet weak var devHatText: NSTextField!
    @IBOutlet weak var devLeftScheme: NSPopUpButton!
    @IBOutlet weak var devRightScheme: NSPopUpButton!
    @IBOutlet weak var devHatScheme: NSPopUpButton!

    
    var selectedDev: GamePad? {
        if devSelector.indexOfSelectedItem == 0 {
            return controller!.gamePadManager.gamePads[3]
        } else {
            return controller!.gamePadManager.gamePads[4]
        }
    }

    override func refresh() {

        guard isViewLoaded, controller != nil else { return }
                
        let pad = selectedDev

        func property(_ key: String) -> String {
            return pad?.property(key: key) ?? "-"
        }

        // Let us notify when the device is pulled
        pad?.notify = true
        
        let db = myAppDelegate.database
        let vend = property(kIOHIDVendorIDKey)
        let prod = property(kIOHIDProductIDKey)

        debug(.hid, "\(db.custom)")
        
        devManufacturer.stringValue = property(kIOHIDManufacturerKey)
        devProduct.stringValue = property(kIOHIDProductKey)
        devVersion.stringValue = property(kIOHIDVersionNumberKey)
        devVendorID.stringValue = vend
        devProductID.stringValue = prod
        devTransport.stringValue = property(kIOHIDTransportKey)
        devUsagePage.stringValue = property(kIOHIDPrimaryUsagePageKey)
        devLocationID.stringValue = property(kIOHIDLocationIDKey)
        devUniqueID.stringValue = property(kIOHIDUniqueIDKey)

        if let usageDescription = pad?.device?.usageDescription {
            devUsage.stringValue = usageDescription
        } else {
            devUsage.stringValue = property(kIOHIDPrimaryUsageKey)
        }

        devLeftScheme.selectItem(withTag: db.left(vendorID: vend, productID: prod))
        devRightScheme.selectItem(withTag: db.right(vendorID: vend, productID: prod))
        devHatScheme.selectItem(withTag: db.hatSwitch(vendorID: vend, productID: prod))
        
        if pad?.isKnown == true {
            devInfoBoxTitle.stringValue = ""
            devInfoBoxTitle.textColor = .secondaryLabelColor
        } else if pad?.isKnown == false {
            devInfoBoxTitle.stringValue = "This device is not known to the emulator. It may or may not work."
            devInfoBoxTitle.textColor = .warningColor
        } else {
            devInfoBoxTitle.stringValue = "Not connected"
            devInfoBoxTitle.textColor = .secondaryLabelColor
        }
        
        devImage.isHidden = pad == nil
        devLeftText.isHidden = pad == nil
        devRightText.isHidden = pad == nil
        devHatText.isHidden = pad == nil
        devLeftScheme.isHidden = pad == nil
        devRightScheme.isHidden = pad == nil
        devHatScheme.isHidden = pad == nil
        devActivity.isHidden = pad == nil
        devActivity2.isHidden = pad == nil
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

        refresh()
    }
    
    @IBAction func devLeftAction(_ sender: NSPopUpButton!) {
        
        let selectedTag = "\(sender.selectedTag())"

        if let device = selectedDev {
            myAppDelegate.database.setLeft(vendorID: device.vendorID,
                                           productID: device.productID,
                                           selectedTag)
            device.updateMappingScheme()
        }
        refresh()
    }

    @IBAction func devRightAction(_ sender: NSPopUpButton!) {
        
        let selectedTag = "\(sender.selectedTag())"

        if let device = selectedDev {
            myAppDelegate.database.setRight(vendorID: device.vendorID,
                                            productID: device.productID,
                                            selectedTag)
            device.updateMappingScheme()
        }
        refresh()
    }

    @IBAction func devHatSwitchAction(_ sender: NSPopUpButton!) {
        
        let selectedTag = "\(sender.selectedTag())"
        
        if let device = selectedDev {
            myAppDelegate.database.setHatSwitch(vendorID: device.vendorID,
                                                productID: device.productID,
                                                selectedTag)
            device.updateMappingScheme()
        }
        refresh()
    }
        
    override func preset(tag: Int) {
                
        if let device = selectedDev {
            
            let db = myAppDelegate.database
            db.setLeft(vendorID: device.vendorID, productID: device.productID, nil)
            db.setRight(vendorID: device.vendorID, productID: device.productID, nil)
            db.setHatSwitch(vendorID: device.vendorID, productID: device.productID, nil)
            device.updateMappingScheme()
        }
        
        refresh()
    }

    override func save() {

        pref.saveDevicesUserDefaults()
        myAppDelegate.database.save()
    }
}
