// -----------------------------------------------------------------------------
// This file is part of Tiara2600
//
// Copyright (C) Dirk W. Hoffmann. www.dirkwhoffmann.de
// Licensed under the GNU General Public License v3
//
// See https://www.gnu.org for license information
// -----------------------------------------------------------------------------

extension MetalView {

    //
    // Keyboard events
    //
    
    override func keyDown(with event: NSEvent) {

        parent.keyboard.keyDown(with: event)
    }
    
    override func keyUp(with event: NSEvent) {

        parent.keyboard.keyUp(with: event)
    }
    
    override func flagsChanged(with event: NSEvent) {
        
        // Check for a mouse controlling key combination
        if parent.metal.checkForMouseKeys(with: event) { return }
        
        // Save modifier flags (needed by the TouchBar)
        parent.modifierFlags = event.modifierFlags
        
        parent.keyboard.flagsChanged(with: event)
    }
    
    //
    // Mouse events
    //
    
    func retainMouse() {
        
        NSCursor.hide()
        CGAssociateMouseAndMouseCursorPosition(boolean_t(truncating: false))
        gotMouse = true
    }
    
    func releaseMouse() {
        
        NSCursor.unhide()
        CGAssociateMouseAndMouseCursorPosition(boolean_t(truncating: true))
        gotMouse = false
    }
    
    override func updateTrackingAreas() {

        let options: NSTrackingArea.Options = [ .activeInKeyWindow, .mouseEnteredAndExited ]
        
        if trackingArea != nil {
            removeTrackingArea(trackingArea!)
        }
        trackingArea = NSTrackingArea(rect: self.bounds, options: options, owner: self, userInfo: nil)
        addTrackingArea(trackingArea!)
    }
    
    override func mouseEntered(with event: NSEvent) {
        
        insideTrackingArea = true
        
        // Check if we need to retain the mouse
        if prefs.retainMouseByEntering {
   
            // Only retain if the user didn't shake the mouse recently
            if DispatchTime.diffMilliSec(lastShake) > UInt64(500) {
                retainMouse()
            } else {
                loginfo(.events, "Last shake too recent")
            }
        }
    }
    
    override func mouseExited(with event: NSEvent) {
        
        insideTrackingArea = false
        releaseMouse()
    }

    override func mouseDown(with event: NSEvent) {

        if !gotMouse {
            if prefs.retainMouseByClick && insideTrackingArea && !renderer.dropZone.isVisible { retainMouse() }
            return
        }

        if mouse2 == nil || event.deviceID != 0 {
            mouse1!.processMouseButton(0, down: true)
        } else {
            mouse2!.processMouseButton(0, down: true)
        }
    }
    
    override func mouseUp(with event: NSEvent) {

        if !gotMouse { return }

        if mouse2 == nil || event.deviceID != 0 {
            mouse1!.processMouseButton(0, down: false)
        } else {
            mouse2!.processMouseButton(0, down: false)
        }
    }

    override func rightMouseDown(with event: NSEvent) {

        if !gotMouse { return }
        
        if mouse2 == nil || event.deviceID != 0 {
            mouse1!.processMouseButton(1, down: true)
        } else {
            mouse2!.processMouseButton(1, down: true)
        }
    }

    override func rightMouseUp(with event: NSEvent) {

        if !gotMouse { return }
        
        if mouse2 == nil || event.deviceID != 0 {
            mouse1!.processMouseButton(1, down: false)
        } else {
            mouse2!.processMouseButton(1, down: false)
        }
    }
        
    override func mouseMoved(with event: NSEvent) {
        
        if !gotMouse { return }
        
        let dxdy = NSPoint(x: event.deltaX, y: event.deltaY)

        // Report the new location to the mouse
        if mouse2 == nil || event.deviceID != 0 {
            mouse1!.processMouseEvents(delta: dxdy)
        } else {
            mouse2!.processMouseEvents(delta: dxdy)
        }
    }
    
    override func mouseDragged(with event: NSEvent) {

        mouseMoved(with: event)
    }
    
    override func rightMouseDragged(with event: NSEvent) {
        
        mouseMoved(with: event)
    }

    func checkForMouseKeys(with event: NSEvent) -> Bool {
                
        if !gotMouse && prefs.retainMouseWithKeys {
            
            switch prefs.retainMouseKeyComb {
              
            case 0 where event.modifierFlags.contains([.option, .command]),
                 1 where event.modifierFlags.contains([.option, .control]):
                
                retainMouse()
                return true
                
            default: break
            }

        } else if gotMouse && prefs.releaseMouseWithKeys {
            
            switch prefs.releaseMouseKeyComb {
                
            case 0 where event.modifierFlags.contains([.option, .command]),
                 1 where event.modifierFlags.contains([.option, .control]):
                
                releaseMouse()
                return true
                
            default: break
            }
        }
        return false
    }
}
