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

        let first = CartType.A26_0840.rawValue
        let last = CartType.A26_X07.rawValue

        for i in first ... last {

            let item = CartType(rawValue: i)
            cartType.addItem(withTitle: item!.description)
            cartType.lastItem!.tag = i
        }
    }

    override func refresh() {

        guard isViewLoaded, controller != nil else { return }

        func validCartType(_ type: CartType) -> Bool {

            return type.rawValue >= CartType.A26_0840.rawValue &&
            type.rawValue <= CartType.A26_X07.rawValue
        }

        if let emu = emu {

            let traits = emu.cartPort.traits

            let type = traits.cartType
            let hasCart = type != .NONE
            let known = hasCart && type != .UNKNOWN
            let name = traits.name != nil ? String(cString: traits.name) : ""
            let manufacturer = traits.manufacturer != nil ? String(cString: traits.manufacturer) : ""
            let supported = traits.supported

            let romMissing = NSImage(named: "cart_missing")
            let romDefault = NSImage(named: "cart_original")

            // Icons
            cartDropView.image = hasCart ? romDefault : romMissing
            cartDeleteButton.isHidden = !hasCart

            // Labels
            if hasCart {

                cartName.stringValue = name == "" ? "Unknown cartridge" : name
                cartManufacturer.stringValue = manufacturer
                cartModel.stringValue = ""
                cartType.stringValue = type.description

            } else {

                cartName.stringValue = "No cartridge"
                cartManufacturer.stringValue = "Use drag and drop to attach a cartridge"
                cartModel.stringValue = ""
                cartType.stringValue = ""
            }
            
            // PopUps
            cartType.isHidden = !hasCart
            if validCartType(type) {
                cartType.selectItem(withTag: traits.cartType.rawValue)
                cartType.isEnabled = true
            } else {
                cartType.isEnabled = false
            }
            cartWarning.isHidden = !hasCart || supported
        }
    }

    //
    // Action methods
    //

    @IBAction func cartDeleteAction(_ sender: Any!) {

        emu?.cartPort.detachCartridge()
        refresh()
    }

    @IBAction func cartSetTypeAction(_ sender: NSPopUpButton!) {

        emu?.setAsync(.CART_TYPE, value: sender.selectedTag())
        refresh()
    }

    override func preset(tag: Int) {

        emu?.cartPort.revertCartType()
        refresh()
    }

}
