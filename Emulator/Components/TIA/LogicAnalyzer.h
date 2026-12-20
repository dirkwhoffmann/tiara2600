// -----------------------------------------------------------------------------
// This file is part of Tiara2600
//
// Copyright (C) Dirk W. Hoffmann. www.dirkwhoffmann.de
// This FILE is dual-licensed. You are free to choose between:
//
//     - The GNU General Public License v3 (or any later version)
//     - The Mozilla Public License v2
//
// SPDX-License-Identifier: GPL-3.0-or-later OR MPL-2.0
// -----------------------------------------------------------------------------

#pragma once

#include "LogicAnalyzerTypes.h"
#include "SubComponent.h"
#include "BeamTraps.h"
#include "utl/gfx/Colors.h"
#include "Constants.h"

namespace tiara {

class LogicAnalyzer final : public SubComponent {

    friend class TIA;

    // Number of logic analyzer channels
    static constexpr isize cnt = 4;

    Descriptions descriptions = {{

        .name           = "LogicAnalyzer",
        .description    = "Logic Analyzer",
        .shell          = "la"
    }};

    Options options = {

        Opt::LA_PROBE0,
        Opt::LA_PROBE1,
        Opt::LA_PROBE2,
        Opt::LA_PROBE3
    };

    // Data buffer
    LaSignals data[Texture::height][Texture::width];

    // Observed signals
    Probe probe[cnt];

public:

    // Beamtraps
    Beamtraps beamtraps = Beamtraps(tia);


    //
    // Methods
    //
    
public:
    
    LogicAnalyzer(Atari &ref);

    LogicAnalyzer& operator= (const LogicAnalyzer& other) {

        CLONE_ARRAY(probe)

        return *this;
    }


    //
    // Methods from Serializable
    //

public:

    template <class T>
    void serialize(T& worker)
    {
        if (isResetter(worker)) return;

        worker

        << probe;

    } SERIALIZERS(serialize);


    //
    // Methods from CoreComponent
    //

public:

    const Descriptions &getDescriptions() const override { return descriptions; }

private:

    void _dump(Category category, std::ostream& os) const override;


    //
    // Methods from Configurable
    //

public:

    const Options &getOptions() const override { return options; }
    i64 getOption(Opt opt) const override;
    void checkOption(Opt opt, i64 value) override;
    void setOption(Opt opt, i64 value) override;


    //
    // Accessing data
    //

    const LaSignals *getData(isize line) const;


    //
    // Recording
    //

public:

    // Reads the selected probes
    void recordSignals();


    //
    // Handlers
    //

    // Frame handlers
    void sofHandler(isize y);
    void eofHandler();
};

}
