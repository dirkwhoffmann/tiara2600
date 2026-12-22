// -----------------------------------------------------------------------------
// This file is part of Tiara2600
//
// Copyright (C) Dirk W. Hoffmann. www.dirkwhoffmann.de
// Licensed under the GNU General Public License v3
//
// See https://www.gnu.org for license information
// -----------------------------------------------------------------------------

extension MyController {

    var hourglassIcon: NSImage? {

        return NSImage(named: emu?.info.warping == true ? "warpOnTemplate" : "warpOffTemplate")
    }

    public func refreshStatusBar() {

        if let emu = emu {

            let c64state = emu.info
            let running = c64state.running
            let tracking = c64state.tracking
            let warping = c64state.warping
            let boost = emu.get(.ATARI_SPEED_BOOST)

            // Remote server icon
            refreshStatusBarServerIcon()

            // Warp mode
            refreshStatusBarWarpIcon()

            // Speed adjust
            speedStepper.integerValue = boost
            speedStepper.toolTip = "\(boost) %"

            // Visibility
            let items: [NSView: Bool] = [

                haltIcon: jammed,
                serverIcon: true,
                trackIcon: tracking,
                muteIcon: warping || muted,
                warpIcon: running,
                activityType: running,
                activityInfo: running,
                activityBar: running,
                speedStepper: running
            ]

            for (item, visible) in items {
                item.isHidden = !visible || !statusBar
            }
        }
    }

    func refreshStatusBarServerIcon() {

        if let emu = emu {

            serverIcon.image = emu.remoteManager.icon
            serverIcon.toolTip = "Servers"
        }
    }

    func refreshStatusBarWarpIcon() {

        warpIcon.image = hourglassIcon
    }

    func showStatusBar(_ value: Bool) {

        if statusBar != value {

            if value {

                metal.adjustHeight(-26.0)
                window?.setContentBorderThickness(26, for: .minY)
                adjustWindowSize(dy: 26.0)

            } else {

                metal.adjustHeight(26.0)
                window?.setContentBorderThickness(0.0, for: .minY)
                adjustWindowSize(dy: -26.0)
            }

            statusBar = value
            refreshStatusBar()
        }
    }

    func updateSpeedometer() {

        func setColor(color: [NSColor]) {

            let min = activityBar.minValue
            let max = activityBar.maxValue
            let cur = (activityBar.doubleValue - min) / (max - min)

            let index =
            cur < 0.15 ? 0 :
            cur < 0.40 ? 1 :
            cur < 0.60 ? 2 :
            cur < 0.85 ? 3 : 4

            activityBar.fillColor = color[index]
        }

        if let emu = emu {

            let state = emu.cpu.info
            // print("cycle = \(state.cycle)")
            speedometer.updateWith(cycle: state.cycle,
                                   emuFrame: Int64(emu.atari.info.frame),
                                   gpuFrame: renderer.frames)

            switch activityType.selectedTag() {

            case 0:
                let mhz = speedometer.mhz
                activityBar.maxValue = 24
                activityBar.doubleValue = 10 * mhz
                activityInfo.stringValue = String(format: "%.2f MHz", mhz)
                setColor(color: [.systemRed, .systemYellow, .systemGreen, .systemYellow, .systemRed])

            case 1:
                let fps = emu.stats.fps
                activityBar.maxValue = 120
                activityBar.doubleValue = fps
                activityInfo.stringValue = String(format: "%d Hz", Int(fps))
                setColor(color: [.systemRed, .systemYellow, .systemGreen, .systemYellow, .systemRed])

            case 2:
                let cpu = Int(emu.stats.cpuLoad * 100)
                activityBar.maxValue = 100
                activityBar.integerValue = cpu
                activityInfo.stringValue = String(format: "%d%% CPU", cpu)
                setColor(color: [.systemGreen, .systemGreen, .systemGreen, .systemYellow, .systemRed])

            case 3:
                let fps = speedometer.gpuFps
                activityBar.maxValue = 120
                activityBar.doubleValue = fps
                activityInfo.stringValue = String(format: "%d FPS", Int(fps))
                setColor(color: [.systemRed, .systemYellow, .systemGreen, .systemYellow, .systemRed])

            case 4:
                let fill = emu.audioPort.stats.fillLevel * 100.0
                activityBar.maxValue = 100
                activityBar.doubleValue = fill
                activityInfo.stringValue = String(format: "Fill level %d%%", Int(fill))
                setColor(color: [.systemRed, .systemYellow, .systemGreen, .systemYellow, .systemRed])

            default:
                activityBar.integerValue = 0
                activityInfo.stringValue = "???"
            }
        }
    }

    //
    // Action methods
    //

    @IBAction func warpAction(_ sender: Any!) {

        switch Warp(rawValue: config.warpMode) {

        case .NEVER: config.warpMode = Warp.ALWAYS.rawValue
        case .ALWAYS: config.warpMode = Warp.NEVER.rawValue

        default:
            fatalError()
        }

        refreshStatusBar()
        myAppDelegate.settingsController?.refresh()
    }

    @IBAction func activityTypeAction(_ sender: NSPopUpButton!) {

        refreshStatusBar()
    }

    @IBAction func speedAction(_ sender: NSStepper!) {

        // Round the value to the next number dividable by 5
        var value = Int(round(sender.doubleValue / 5.0)) * 5

        // Make sure the value is in the valid range
        if value < 50 { value = 50 }
        if value > 200 { value = 200 }

        emu?.setAsync(.ATARI_SPEED_BOOST, value: value)
    }

    // Opens a menu above the server icon which lists all servers
    @IBAction func serverIconAction(_ sender: NSButton!) {

        guard let emu = emu else { return }
        let info = emu.remoteManager.info

        let servers: [(String, RemoteServerInfo)] = [
            ("Remote Shell", info.rshInfo),
            ("RPC Server", info.rpcInfo),
            ("Prometheus Server", info.promInfo),
            ("MCP Server", info.mcpInfo)
        ]

        let style = NSMutableParagraphStyle()
        style.tabStops = [ NSTextTab(textAlignment: .right, location: 200) ]

        let menu = NSMenu()
        for (tag, server) in servers.enumerated() {

            let (name, state) = describe(server.1.state, name: server.0)
            let title = NSMutableAttributedString(string: "\(name)\t\(state.0)",
                                                  attributes: [ .font: NSFont.menuFont(ofSize: 0),
                                                                .paragraphStyle: style ])
            title.addAttribute(.foregroundColor, value: NSColor.secondaryLabelColor,
                               range: NSRange(location: title.length - state.0.utf16.count,
                                              length: state.0.utf16.count))

            let item = NSMenuItem(title: name, action: #selector(toggleServerAction(_:)), keyEquivalent: "")
            item.attributedTitle = title
            item.image = led(color: state.1)
            item.target = self
            item.tag = tag
            menu.addItem(item)
        }

        // Place the menu above the button, aligned with its right edge
        let y = sender.isFlipped ? -menu.size.height : sender.bounds.height + menu.size.height
        menu.popUp(positioning: nil,
                   at: NSPoint(x: sender.bounds.width - menu.size.width, y: y),
                   in: sender)
    }

    // Returns the name of a server together with the name and color of its state
    private func describe(_ state: SrvState, name: String) -> (String, (String, NSColor)) {

        switch state {
        case .WAITING:   return (name, ("Waiting", .systemGray))
        case .STARTING:  return (name, ("Starting", .systemYellow))
        case .LISTENING: return (name, ("Listening", .systemYellow))
        case .CONNECTED: return (name, ("Connected", .systemGreen))
        case .STOPPING:  return (name, ("Stopping", .systemRed))
        case .INVALID:   return (name, ("Halted", .systemRed))
        default:         return (name, ("Off", .systemGray))
        }
    }

    private func led(color: NSColor) -> NSImage {

        return NSImage(size: NSSize(width: 10, height: 10), flipped: false) { rect in

            color.setFill()
            NSBezierPath(ovalIn: rect.insetBy(dx: 0.5, dy: 0.5)).fill()
            return true
        }
    }

    // Switches a server on or off (the tag is the position in the menu)
    @objc func toggleServerAction(_ sender: NSMenuItem) {

        switch sender.tag {
        case 0: toggle(.RSH)
        case 1: toggle(.RPC)
        case 2: toggle(.PROM)
        case 3: toggle(.MCP)
        default: fatalError()
        }
    }

    private func toggle(_ server: ServerType) {

        config.setServerEnable(server, !config.serverEnable(server))
    }

    @IBAction func speedResetAction(_ sender: Any!) {

        emu?.setAsync(.ATARI_SPEED_BOOST, value: 100)
    }
}
