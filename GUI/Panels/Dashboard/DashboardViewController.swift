// -----------------------------------------------------------------------------
// This file is part of Tiara2600
//
// Copyright (C) Dirk W. Hoffmann. www.dirkwhoffmann.de
// Licensed under the GNU General Public License v3
//
// See https://www.gnu.org for license information
// -----------------------------------------------------------------------------

import SwiftUI

enum PanelType: Int {

    case Combined       = 0
    case AtariMhz       = 1
    case AtariFps       = 2
    case HostLoad       = 3
    case HostFps        = 4
    case AudioFillLevel = 5
    case Waveform       = 6
    case Wsync          = 7
}

@MainActor
class OverviewController: NSViewController {

    @IBOutlet weak var hostLoadBox: NSBox!
    @IBOutlet weak var hostFpsBox: NSBox!
    @IBOutlet weak var emuFpsBox: NSBox!
    @IBOutlet weak var emuMhzBox: NSBox!
    @IBOutlet weak var fillLevelBox: NSBox!
    @IBOutlet weak var waveformLBox: NSBox!
    @IBOutlet weak var wsyncBox: NSBox!
}

class DashboardViewController: NSViewController {

    @IBOutlet weak var containerView: NSView!

    var emu: EmulatorProxy?
    var myController: MyController?

    var type: PanelType? {
        didSet {
            switchToPanel(type: type)
        }
    }

    var multiPanelController: NSViewController!
    var singlePanelController: NSViewController!

    let emuFpsPanel = AtariFpsPanel(frame: NSRect.zero)
    let emuMhzPanel = AtariMhzPanel(frame: NSRect.zero)
    let hostLoadPanel = HostLoadPanel(frame: NSRect.zero)
    let hostFpsPanel = HostFpsPanel(frame: NSRect.zero)
    let fillLevelPanel = AudioFillLevelPanel(frame: NSRect.zero)
    let waveformLPanel = WaveformPanel(frame: NSRect.zero, channel: 0)
    let wsyncPanel = WsyncPanel(frame: NSRect.zero)

    override func viewDidLoad() {

        super.viewDidLoad()

        // Get the storyboard from the resources bundle
        let storyboard = NSStoryboard(name: "Dashboard", bundle: nil)

        // Load the view controllers from the storyboard
        multiPanelController = storyboard.instantiateController(withIdentifier: "ViewController1") as? NSViewController
        singlePanelController = storyboard.instantiateController(withIdentifier: "ViewController2") as? NSViewController
    }

    private func switchToPanel(type: PanelType?) {

        guard let type = type else { return }

        func add(_ subView: NSView, to parentView: NSView) {

            // Add padding to the SwiftUI view
            if let panel = subView as? DashboardPanel {
                if parentView is NSBox {
                    panel.padding = SwiftUICore.EdgeInsets(top: 4.0, leading: 4.0, bottom: 0.0, trailing: 4.0)
                } else {
                    panel.padding = SwiftUICore.EdgeInsets(top: 8.0, leading: 8.0, bottom: 8.0, trailing: 8.0)
                }
            }

            // Add the view
            parentView.addSubview(subView)
            (parentView as? NSBox)?.isTransparent = true

            // Let the added view span the entire area of the parent view
            subView.translatesAutoresizingMaskIntoConstraints = false
            NSLayoutConstraint.activate([
                subView.leadingAnchor.constraint(equalTo: parentView.leadingAnchor),
                subView.trailingAnchor.constraint(equalTo: parentView.trailingAnchor),
                subView.topAnchor.constraint(equalTo: parentView.topAnchor),
                subView.bottomAnchor.constraint(equalTo: parentView.bottomAnchor)
            ])
        }

        switch type {

        case .Combined:

            view.window?.minSize = .zero
            switchToViewController(controller: multiPanelController)
            view.window?.minSize = NSSize(width: 520, height: 300)

            if let controller = children.first as? OverviewController {

                add(emuMhzPanel, to: controller.emuMhzBox)
                add(emuFpsPanel, to: controller.emuFpsBox)
                add(hostLoadPanel, to: controller.hostLoadBox)
                add(hostFpsPanel, to: controller.hostFpsBox)
                add(fillLevelPanel, to: controller.fillLevelBox)
                add(waveformLPanel, to: controller.waveformLBox)
                add(wsyncPanel, to: controller.wsyncBox)
            }

        default:

            view.window?.minSize = .zero
            switchToViewController(controller: singlePanelController)
            view.window?.minSize = NSSize(width: 200, height: 160)

            if let view = children.first?.view {

                // Remove the old view
                for oldView in view.subviews { oldView.removeFromSuperview() }

                switch type {

                case .AtariMhz: add(emuMhzPanel, to: view)
                case .AtariFps: add(emuFpsPanel, to: view)
                case .HostLoad: add(hostLoadPanel, to: view)
                case .HostFps: add(hostFpsPanel, to: view)
                case .AudioFillLevel: add(fillLevelPanel, to: view)
                case .Waveform: add(waveformLPanel, to: view)
                case .Wsync: add(wsyncPanel, to: view)

                default:
                    fatalError()
                }
            }
        }
    }

    private func switchToViewController(controller newController: NSViewController) {

        if let currentController = children.first {

            // Remove the current view controller and its view
            currentController.view.removeFromSuperview()
            currentController.removeFromParent()
        }

        // Add the new view controller and its view
        let newView = newController.view
        addChild(newController)
        containerView.addSubview(newView)

        // Resize the window
        view.window?.setContentSize(newView.frame.size)

        // Make the new view span the entire area
        newView.translatesAutoresizingMaskIntoConstraints = false
        NSLayoutConstraint.activate([
            newView.topAnchor.constraint(equalTo: containerView.topAnchor),
            newView.bottomAnchor.constraint(equalTo: containerView.bottomAnchor),
            newView.leadingAnchor.constraint(equalTo: containerView.leadingAnchor),
            newView.trailingAnchor.constraint(equalTo: containerView.trailingAnchor)
        ])
    }

    // Adjusts the range of the refresh rate panel to the video standard (PAL or NTSC)
    func updateFpsRange() {

        guard let fps = emu?.tia.traits.fps else { return }

        let range = 0...Double(2 * fps)
        if emuFpsPanel.model.range != range { emuFpsPanel.model.range = range }
    }

    func continuousRefresh() {

        guard let emu = emu else { return }
        guard let myController = myController else { return }

        // Host
        let stats = emu.stats
        hostLoadPanel.model.add(stats.cpuLoad)
        hostFpsPanel.model.add(myController.speedometer.gpuFps)

        // Emulator
        emuFpsPanel.model.add(stats.fps)
        updateFpsRange()
        emuMhzPanel.model.add(myController.speedometer.mhz)
        wsyncPanel.model.add(emu.tia.stats.wsyncHalt)

        // Audio
        fillLevelPanel.model.add(emu.audioPort.stats.fillLevel)
        waveformLPanel.update()
    }
}
