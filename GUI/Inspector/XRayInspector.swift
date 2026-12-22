// -----------------------------------------------------------------------------
// This file is part of Tiara2600
//
// Copyright (C) Dirk W. Hoffmann. www.dirkwhoffmann.de
// Licensed under the GNU General Public License v3
//
// See https://www.gnu.org for license information
// -----------------------------------------------------------------------------

class XRayInspector: Inspector {

    // Outlets
    @IBOutlet weak var xrayMode: NSPopUpButton!

    @IBOutlet weak var xrayChannel0: NSButton!
    @IBOutlet weak var xrayChannel1: NSButton!
    @IBOutlet weak var xrayChannel2: NSButton!
    @IBOutlet weak var xrayChannel3: NSButton!
    @IBOutlet weak var xrayChannel4: NSButton!
    @IBOutlet weak var xrayChannel5: NSButton!
    @IBOutlet weak var xrayChannel6: NSButton!
    @IBOutlet weak var xrayChannel7: NSButton!
    @IBOutlet weak var xrayChannel8: NSButton!

    @IBOutlet weak var xrayColor0: NSColorWell!
    @IBOutlet weak var xrayColor1: NSColorWell!
    @IBOutlet weak var xrayColor2: NSColorWell!
    @IBOutlet weak var xrayColor3: NSColorWell!
    @IBOutlet weak var xrayColor4: NSColorWell!
    @IBOutlet weak var xrayColor5: NSColorWell!
    @IBOutlet weak var xrayColor6: NSColorWell!
    @IBOutlet weak var xrayColor7: NSColorWell!
    @IBOutlet weak var xrayColor8: NSColorWell!

    @IBOutlet weak var xrayOverlay: NSButton!
    @IBOutlet weak var xrayDisplayMode: NSPopUpButton!
    @IBOutlet weak var xrayOpacity: NSSlider!
    @IBOutlet weak var xrayGPU: NSButton!
    @IBOutlet weak var xrayZoomOut: NSButton!
    @IBOutlet weak var xrayChannelBox: NSBox!

    @IBOutlet weak var xrayDmaView: DmaView!

    // Same order as XRayChannel and XRayLayer in the core
    static let channelNames = [ "Playfield writes", "Player writes", "Missile and ball writes",
                                "Color writes", "Motion writes", "Sound writes",
                                "CPU wait cycles", "HMOVE activity", "Blanking areas" ]

    static let layerNames = [ "Playfield", "Ball", "Missile 0", "Missile 1",
                              "Player 0", "Player 1", "Background" ]

    var channels: [NSButton] {
        [xrayChannel0, xrayChannel1, xrayChannel2, xrayChannel3, xrayChannel4,
         xrayChannel5, xrayChannel6, xrayChannel7, xrayChannel8]
    }

    var colors: [NSColorWell] {
        [xrayColor0, xrayColor1, xrayColor2, xrayColor3, xrayColor4,
         xrayColor5, xrayColor6, xrayColor7, xrayColor8]
    }

    override var displayedPanel: Panel { return .xray }

    func channelOption(_ nr: Int) -> Opt { Opt(rawValue: Opt.XRAY_CHANNEL0.rawValue + nr)! }
    func colorOption(_ nr: Int) -> Opt { Opt(rawValue: Opt.XRAY_COLOR0.rawValue + nr)! }

    override func refreshPanel(count: Int, full: Bool) {

        guard let emu = emu else { return }

        if full {

            let mode = emu.get(.XRAY_MODE)
            let layers = mode == tiara.XRayMode.LAYERS.rawValue
            let selectable = mode == tiara.XRayMode.SIGNALS.rawValue || layers
            let cutLayers = emu.get(.XRAY_CUT_LAYERS)
            let overlay = emu.get(.XRAY_OVERLAY) != 0

            xrayMode.selectItem(withTag: mode)

            // In layer mode, the rows show the layers (they share the colors)
            for (nr, button) in channels.enumerated() {

                let visible = !layers || nr < XRayInspector.layerNames.count
                button.isHidden = !visible
                colors[nr].isHidden = !visible
                if !visible { continue }

                button.title = layers ? XRayInspector.layerNames[nr] : XRayInspector.channelNames[nr]
                button.state = (layers ? (cutLayers >> nr) & 1 : emu.get(channelOption(nr))) != 0 ? .on : .off
                colors[nr].setColor(UInt32(truncatingIfNeeded: emu.get(colorOption(nr))))
            }

            // The channels only exist in the signal and the layer inspector
            xrayChannelBox.isHidden = !selectable
            xrayChannelBox.title = layers ? "Cut Layers" : "Signals"

            // The overlay settings are grayed out while X-Ray is off
            let active = mode != tiara.XRayMode.NONE.rawValue

            xrayOverlay.state = overlay ? .on : .off
            xrayOverlay.isEnabled = active
            xrayDisplayMode.selectItem(withTag: emu.get(.XRAY_OVERLAY_STYLE))
            xrayDisplayMode.isEnabled = active && overlay
            xrayOpacity.integerValue = emu.get(.XRAY_OVERLAY_OPACITY)
            xrayOpacity.isEnabled = xrayDisplayMode.isEnabled
            xrayGPU.state = emu.get(.XRAY_COMPOSITOR) == tiara.XRayCompositor.GPU.rawValue ? .on : .off
            xrayGPU.isEnabled = xrayDisplayMode.isEnabled
            xrayZoomOut.state = parent.renderer.canvas.zoomedOut ? .on : .off
        }

        if full || count % 2 == 0 { xrayDmaView.update() }
    }

    //
    // Action methods
    //

    @IBAction func modeAction(_ sender: NSPopUpButton!) {

        emu?.setAsync(.XRAY_MODE, value: sender.selectedTag())
        fullRefresh()
    }

    @IBAction func channelAction(_ sender: NSButton!) {

        if emu?.get(.XRAY_MODE) == tiara.XRayMode.LAYERS.rawValue {

            let layers = emu?.get(.XRAY_CUT_LAYERS) ?? 0
            let mask = 1 << sender.tag
            emu?.setAsync(.XRAY_CUT_LAYERS, value: sender.state == .on ? layers | mask : layers & ~mask)

        } else {

            emu?.setAsync(channelOption(sender.tag), enable: sender.state == .on)
        }
        fullRefresh()
    }

    @IBAction func colorAction(_ sender: NSColorWell!) {

        // The core expects ABGR
        let (r, g, b) = sender.color.usingColorSpace(.deviceRGB)?.rgb() ?? (0, 0, 0)
        let abgr = 0xFF << 24 | b << 16 | g << 8 | r
        emu?.setAsync(colorOption(sender.tag), value: abgr)
        fullRefresh()
    }

    @IBAction func overlayAction(_ sender: NSButton!) {

        emu?.setAsync(.XRAY_OVERLAY, enable: sender.state == .on)
        fullRefresh()
    }

    @IBAction func displayModeAction(_ sender: NSPopUpButton!) {

        emu?.setAsync(.XRAY_OVERLAY_STYLE, value: sender.selectedTag())
        fullRefresh()
    }

    @IBAction func opacityAction(_ sender: NSSlider!) {

        emu?.setAsync(.XRAY_OVERLAY_OPACITY, value: sender.integerValue)
    }

    @IBAction func gpuAction(_ sender: NSButton!) {

        let compositor = sender.state == .on ? tiara.XRayCompositor.GPU : tiara.XRayCompositor.CPU
        emu?.setAsync(.XRAY_COMPOSITOR, value: compositor.rawValue)
    }

    // Shows the entire texture, including the blank areas
    @IBAction func zoomOutAction(_ sender: NSButton!) {

        let zoomedOut = sender.state == .on
        parent.renderer.canvas.zoomedOut = zoomedOut

        if zoomedOut {
            parent.renderer.zoomTextureOut()
        } else {
            parent.renderer.zoomTextureIn()
        }
    }
}
