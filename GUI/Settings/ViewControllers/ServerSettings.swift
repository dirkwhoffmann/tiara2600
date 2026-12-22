// -----------------------------------------------------------------------------
// This file is part of Tiara2600
//
// Copyright (C) Dirk W. Hoffmann. www.dirkwhoffmann.de
// Licensed under the GNU General Public License v3
//
// See https://www.gnu.org for license information
// -----------------------------------------------------------------------------

class ServerSettingsViewController: SettingsViewController {

    // Remote Shell server
    @IBOutlet weak var rshEnable: NSButton!
    @IBOutlet weak var rshTransport: NSPopUpButton!
    @IBOutlet weak var rshPort: RangeField!
    @IBOutlet weak var rshPath: NSTextField!
    @IBOutlet weak var rshStatusIcon: NSImageView!
    @IBOutlet weak var rshStatusText: NSTextField!
    @IBOutlet weak var rshInfo: NSTextField!

    // RPC server
    @IBOutlet weak var rpcEnable: NSButton!
    @IBOutlet weak var rpcTransport: NSPopUpButton!
    @IBOutlet weak var rpcPort: RangeField!
    @IBOutlet weak var rpcPath: NSTextField!
    @IBOutlet weak var rpcStatusIcon: NSImageView!
    @IBOutlet weak var rpcStatusText: NSTextField!
    @IBOutlet weak var rpcInfo: NSTextField!

    // Prometheus server
    @IBOutlet weak var promEnable: NSButton!
    @IBOutlet weak var promTransport: NSPopUpButton!
    @IBOutlet weak var promPort: RangeField!
    @IBOutlet weak var promPath: NSTextField!
    @IBOutlet weak var promStatusIcon: NSImageView!
    @IBOutlet weak var promStatusText: NSTextField!
    @IBOutlet weak var promInfo: NSTextField!

    // MCP server
    @IBOutlet weak var mcpEnable: NSButton!
    @IBOutlet weak var mcpTransport: NSPopUpButton!
    @IBOutlet weak var mcpPort: RangeField!
    @IBOutlet weak var mcpPath: NSTextField!
    @IBOutlet weak var mcpStatusIcon: NSImageView!
    @IBOutlet weak var mcpStatusText: NSTextField!
    @IBOutlet weak var mcpInfo: NSTextField!

    override func viewDidLoad() {

        loginfo(.lifetime)
        [rshPort, rpcPort, promPort, mcpPort].forEach { $0.setRange(0...65535) }
    }

    override func refresh() {

        func prettyPrint(state: SrvState) -> (String, NSColor) {

            switch state {
            case .OFF:          return ("Disconnected", .systemRed)
            case .WAITING:      return ("Waiting", .systemYellow)
            case .STARTING:     return ("Starting", .systemYellow)
            case .LISTENING:    return ("Listening", .systemYellow)
            case .CONNECTED:    return ("Connected", .systemGreen)
            case .STOPPING:     return ("Stopping", .systemYellow)
            case .INVALID:      return ("Invalid", .systemRed)
            default:            return ("???", .textColor)
            }
        }

        // The controls belonging to a server
        struct Row {
            let server: ServerType
            let endpoint: String
            let state: SrvState
            let enable: NSButton
            let transport: NSPopUpButton
            let port: RangeField
            let path: NSTextField
            let icon: NSImageView
            let status: NSTextField
            let info: NSTextField
        }

        func update(_ row: Row) {

            guard let config = config else { return }

            let enabled = config.serverEnable(row.server)
            let protocolTag = config.serverTransport(row.server)
            let color: NSColor = enabled ? .textColor : .secondaryLabelColor
            let format = prettyPrint(state: row.state)

            row.enable.state = enabled ? .on : .off
            row.transport.selectItem(withTag: protocolTag)

            // The port is irrelevant for STDIO, the path only matters for HTTP
            row.port.integerValue = config.serverPort(row.server)
            row.port.isEnabled = enabled
            row.port.isHidden = protocolTag == 0
            row.path.stringValue = row.endpoint
            row.path.isHidden = protocolTag != 2
            row.path.textColor = color
            row.info.textColor = color

            row.icon.contentTintColor = format.1
            row.status.stringValue = format.0
        }

        super.refresh()

        guard let emu = emu else { return }
        let info = emu.remoteManager.info

        update(Row(server: .RSH, endpoint: "/  rsh", state: info.rshInfo.state,
                   enable: rshEnable, transport: rshTransport, port: rshPort, path: rshPath,
                   icon: rshStatusIcon, status: rshStatusText, info: rshInfo))

        update(Row(server: .RPC, endpoint: "/  rpc", state: info.rpcInfo.state,
                   enable: rpcEnable, transport: rpcTransport, port: rpcPort, path: rpcPath,
                   icon: rpcStatusIcon, status: rpcStatusText, info: rpcInfo))

        update(Row(server: .PROM, endpoint: "/  metrics", state: info.promInfo.state,
                   enable: promEnable, transport: promTransport, port: promPort, path: promPath,
                   icon: promStatusIcon, status: promStatusText, info: promInfo))

        update(Row(server: .MCP, endpoint: "/  mcp", state: info.mcpInfo.state,
                   enable: mcpEnable, transport: mcpTransport, port: mcpPort, path: mcpPath,
                   icon: mcpStatusIcon, status: mcpStatusText, info: mcpInfo))
    }

    //
    // Action methods (the tag of each control is the server type)
    //

    @IBAction func enableAction(_ sender: NSButton!) {

        guard let server = ServerType(rawValue: sender.tag) else { return }
        config?.setServerEnable(server, sender.state == .on)
    }

    @IBAction func transportAction(_ sender: NSPopUpButton!) {

        guard let server = ServerType(rawValue: sender.tag) else { return }
        config?.setServerTransport(server, sender.selectedTag())
    }

    @IBAction func portAction(_ sender: NSTextField!) {

        guard let server = ServerType(rawValue: sender.tag) else { return }
        config?.setServerPort(server, sender.integerValue)
    }

    //
    // Presets and Saving
    //

    override func preset(tag: Int) {

        guard let emu = emu else { return }

        emu.suspend()

        // Revert to standard settings
        EmulatorProxy.defaults.removeServerUserDefaults()

        // Update the configuration
        config?.applyServerUserDefaults()

        emu.resume()
    }

    override func save() {

        config?.saveServerUserDefaults()
    }
}
