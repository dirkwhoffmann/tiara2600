// -----------------------------------------------------------------------------
// This file is part of Tiara2600
//
// Copyright (C) Dirk W. Hoffmann. www.dirkwhoffmann.de
// Licensed under the GNU General Public License v3
//
// See https://www.gnu.org for license information
// -----------------------------------------------------------------------------

class CartridgeSettingsViewController: SettingsViewController {

    @IBOutlet weak var cartDropView: RomDropView!
    @IBOutlet weak var cartName: NSTextField!
    @IBOutlet weak var cartManufacturer: NSTextField!
    @IBOutlet weak var cartModel: NSTextField!
    @IBOutlet weak var cartType: NSPopUpButton!
    @IBOutlet weak var cartWarning: NSTextField!
    @IBOutlet weak var cartDeleteButton: NSButton!


    override func viewDidLoad() {

        super.viewDidLoad()

        let first = CartType.A26_2K.rawValue
        let last = CartType.A26_32IN1.rawValue

        for i in first ... last {

            let item = CartType(rawValue: i)
            cartType.addItem(withTitle: item!.description)
            cartType.lastItem!.tag = i
        }
    }

    override func refresh() {

        guard isViewLoaded, controller != nil else { return }

        if let emu = emu {

            let cart = emu.cartPort!

            let type = cart.type
            let hasCart = type != .UNKNOWN
            let name = cart.title ?? ""

            let romMissing = NSImage(named: "cart_missing")
            let romDefault = NSImage(named: "cart_original")

            // Icons
            cartDropView.image = hasCart ? romDefault : romMissing
            cartDeleteButton.isHidden = !hasCart

            // Labels
            if hasCart {

                cartName.stringValue = name == "" ? "Unknown cartridge" : name
                cartManufacturer.stringValue = ""
                cartModel.stringValue = ""
                cartType.stringValue = type.description

            } else {

                cartName.stringValue = "No cartridge"
                cartManufacturer.stringValue = "Use drag and drop to attach a cartridge"
                cartModel.stringValue = ""
                cartType.stringValue = ""
            }
            
            // PopUps (the cartridge type is detected automatically)
            cartType.isHidden = !hasCart
            cartType.selectItem(withTag: type.rawValue)
            cartType.isEnabled = false
            cartWarning.isHidden = true
        }
    }

    //
    // Action methods
    //

    @IBAction func cartDeleteAction(_ sender: Any!) {

        emu?.cartPort.detachCartridge()
        refresh()
    }

}
