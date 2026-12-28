// -----------------------------------------------------------------------------
// This file is part of Tiara2600
//
// Copyright (C) Dirk W. Hoffmann. www.dirkwhoffmann.de
// Licensed under the GNU General Public License v3
//
// See https://www.gnu.org for license information
// -----------------------------------------------------------------------------

import UniformTypeIdentifiers

class MyDocumentController: NSDocumentController {
    
    override func makeDocument(withContentsOf url: URL,
                               ofType typeName: String) throws -> NSDocument {
        
        var doc: NSDocument

        if typeName != UTType.rvm.identifier {

            // For media files and scripts, process the file in a new untitled document
            doc = try super.makeUntitledDocument(ofType: UTType.rvm.identifier)

        } else {

            // For RVMs, follow the standard procedure
            doc = try super.makeDocument(withContentsOf: url, ofType: typeName)
        }

        (doc as? MyDocument)?.launchUrl = url
        return doc
    }
}
