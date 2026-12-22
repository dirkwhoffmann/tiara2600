// -----------------------------------------------------------------------------
// This file is part of Tiara2600
//
// Copyright (C) Dirk W. Hoffmann. www.dirkwhoffmann.de
// Licensed under the GNU General Public License v3
//
// See https://www.gnu.org for license information
// -----------------------------------------------------------------------------

class CapturesSettingsViewController: SettingsViewController {

    // Snapshots
    @IBOutlet weak var snapshotsCompressorPopup: NSPopUpButton!
    @IBOutlet weak var snapshotsAutoDelete: NSButton!
    @IBOutlet weak var snapshotHelp: NSTextField!

    // Screenshots
    @IBOutlet weak var screenshotFormatPopup: NSPopUpButton!
    @IBOutlet weak var screenshotSourcePopup: NSPopUpButton!
    @IBOutlet weak var screenshotCutoutPopup: NSPopUpButton!
    @IBOutlet weak var screenshotCutoutText: NSTextField!
    @IBOutlet weak var screenshotWidth: NSTextField!
    @IBOutlet weak var screenshotWidthText: NSTextField!
    @IBOutlet weak var screenshotHeight: NSTextField!
    @IBOutlet weak var screenshotHeightText: NSTextField!

    override func viewDidLoad() {

        loginfo(.lifetime)
    }

    //
    // Methods from SettingsViewController
    //

    override func refresh() {

        super.refresh()

        // Snapshots
        snapshotsCompressorPopup.selectItem(withTag: pref.snapshotCompressorIntValue)
        snapshotsAutoDelete.state = pref.snapshotAutoDelete ? .on : .off

        let limit = "Each window keeps up to \(MyDocument.maxSnapshots) snapshots in memory. "
        snapshotHelp.stringValue = limit + (pref.snapshotAutoDelete
            ? "The oldest is deleted automatically once the limit is reached."
            : "Manual deletion is required to add another.")

        // Screenshots
        let framebuffer = pref.screenshotSource == .framebuffer
        let custom = pref.screenshotCutout == .custom
        screenshotFormatPopup.selectItem(withTag: pref.screenshotFormatIntValue)
        screenshotSourcePopup.selectItem(withTag: pref.screenshotSourceIntValue)
        screenshotCutoutPopup.selectItem(withTag: pref.screenshotCutoutIntValue)
        screenshotCutoutPopup.isHidden = framebuffer
        screenshotCutoutText.isHidden = framebuffer
        screenshotWidth.integerValue = pref.screenshotWidth
        screenshotWidth.isHidden = !custom || framebuffer
        screenshotWidthText.isHidden = !custom || framebuffer
        screenshotHeight.integerValue = pref.screenshotHeight
        screenshotHeight.isHidden = !custom || framebuffer
        screenshotHeightText.isHidden = !custom || framebuffer
    }

    //
    // Action methods
    //

    @IBAction func snapCompressorAction(_ sender: NSPopUpButton!) {

        pref.snapshotCompressorIntValue = sender.selectedTag()
        refresh()
    }

    @IBAction func autoDeleteSnapshotAction(_ sender: NSButton!) {

        pref.snapshotAutoDelete = sender.state == .on
        refresh()
    }

    @IBAction func screenshotSourceAction(_ sender: NSPopUpButton!) {

        pref.screenshotSourceIntValue = sender.selectedTag()
        refresh()
    }

    @IBAction func screenshotFormatAction(_ sender: NSPopUpButton!) {

        pref.screenshotFormatIntValue = sender.selectedTag()
        refresh()
    }

    @IBAction func screenshotCutoutAction(_ sender: NSPopUpButton!) {

        pref.screenshotCutoutIntValue = sender.selectedTag()
        refresh()
    }

    @IBAction func screenshotWidthAction(_ sender: NSTextField!) {

        pref.screenshotWidth = sender.integerValue
        refresh()
    }

    @IBAction func screenshotHeightAction(_ sender: NSTextField!) {

        pref.screenshotHeight = sender.integerValue
        refresh()
    }

    //
    // Presets and Saving
    //
    
    override func preset(tag: Int) {

        // Revert to standard settings
        EmulatorProxy.defaults.removeCapturesUserDefaults()

        // Apply the new settings
        pref.applyCapturesUserDefaults()
    }

    override func save() {

        pref.saveCapturesUserDefaults()
    }
}
