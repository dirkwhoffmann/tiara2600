// -----------------------------------------------------------------------------
// This file is part of Tiara2600
//
// Copyright (C) Dirk W. Hoffmann. www.dirkwhoffmann.de
// Licensed under the GNU General Public License v3
//
// See https://www.gnu.org for license information
// -----------------------------------------------------------------------------

class GeneralSettingsViewController: SettingsViewController {

    // Fullscreen
    @IBOutlet weak var genAspectRatioButton: NSButton!
    @IBOutlet weak var genExitOnEscButton: NSButton!

    // Misc
    @IBOutlet weak var genEjectUnasked: NSButton!
    @IBOutlet weak var genPauseInBackground: NSButton!
    @IBOutlet weak var genPreventSleep: NSButton!
    @IBOutlet weak var genCloseWithoutAskingButton: NSButton!

    // Mouse
    @IBOutlet weak var genMouseHotkey: NSPopUpButton!
    @IBOutlet weak var genRetainMouseByPressing: NSButton!
    @IBOutlet weak var genRetainMouseByClick: NSButton!
    @IBOutlet weak var genRetainMouseByDoubleClick: NSButton!
    @IBOutlet weak var genReleaseMouseByPressing: NSButton!
    @IBOutlet weak var genReleaseMouseByShaking: NSButton!

    override func refresh() {

        guard isViewLoaded, controller != nil else { return }

        // Fullscreen
        genAspectRatioButton.state = pref.keepAspectRatio ? .on : .off
        genExitOnEscButton.state = pref.exitOnEsc ? .on : .off

        // Miscellaneous
        genEjectUnasked.state = pref.ejectWithoutAsking ? .on : .off
        genCloseWithoutAskingButton.state = pref.closeWithoutAsking ? .on : .off
        genPauseInBackground.state = pref.pauseInBackground ? .on : .off
        genPreventSleep.state = pref.preventSleepWhileRunning ? .on : .off

        // Mouse
        let byPressing = "by pressing " + pref.mouseHotkeyName
        genMouseHotkey.selectItem(withTag: pref.mouseHotkey)
        genRetainMouseByPressing.title = byPressing
        genRetainMouseByPressing.state = pref.retainMouseByPressing ? .on : .off
        genRetainMouseByClick.state = pref.retainMouseByClick ? .on : .off
        genRetainMouseByDoubleClick.state = pref.retainMouseByDoubleClick ? .on : .off
        genReleaseMouseByPressing.title = byPressing
        genReleaseMouseByPressing.state = pref.releaseMouseByPressing ? .on : .off
        genReleaseMouseByShaking.state = pref.releaseMouseByShaking ? .on : .off
    }
    
    //
    // Action methods (Fullscreen)
    //
    
    @IBAction func genAspectRatioAction(_ sender: NSButton!) {
        
        pref.keepAspectRatio = (sender.state == .on)
        refresh()
    }
    
    @IBAction func genExitOnEscAction(_ sender: NSButton!) {
        
        pref.exitOnEsc = (sender.state == .on)
        refresh()
    }
    
    //
    // Action methods (Miscellaneous)
    //
    
    @IBAction func genEjectWithoutAskingAction(_ sender: NSButton!) {
        
        pref.ejectWithoutAsking = (sender.state == .on)
        refresh()
    }

    @IBAction func genPauseInBackgroundAction(_ sender: NSButton!) {
        
        pref.pauseInBackground = (sender.state == .on)
        refresh()
    }
    
    @IBAction func genPreventSleepAction(_ sender: NSButton!) {
        
        pref.preventSleepWhileRunning = (sender.state == .on)
        refresh()
    }
    
    @IBAction func genCloseWithoutAskingAction(_ sender: NSButton!) {
        
        pref.closeWithoutAsking = (sender.state == .on)
        for c in myAppDelegate.controllers {
            c.needsSaving = c.emu?.running ?? false
        }
        refresh()
    }
        
    //
    // Action methods (Mouse)
    //

    @IBAction func genMouseHotkeyAction(_ sender: NSPopUpButton!) {
        
        pref.mouseHotkey = sender.selectedTag()
        refresh()
    }
    
    @IBAction func genRetainMouseAction(_ sender: NSButton!) {
        
        switch sender.tag {
            
        case 0: pref.retainMouseByPressing    = (sender.state == .on)
        case 1: pref.retainMouseByClick       = (sender.state == .on)
        case 2: pref.retainMouseByDoubleClick = (sender.state == .on)
        default: fatalError()
        }

        refresh()
    }
    
    @IBAction func genReleaseMouseAction(_ sender: NSButton!) {
        
        switch sender.tag {
            
        case 0: pref.releaseMouseByPressing = (sender.state == .on)
        case 1: pref.releaseMouseByShaking  = (sender.state == .on)
        default: fatalError()
        }
        
        refresh()
    }

    //
    // Action methods (Misc)
    //
    
    override func preset(tag: Int) {
        
        // Revert to standard settings
        EmulatorProxy.defaults.removeGeneralUserDefaults()

        // Apply the new settings
        pref.applyGeneralUserDefaults()

        refresh()
    }

    override func save() {

        pref.saveGeneralUserDefaults()
    }
}
