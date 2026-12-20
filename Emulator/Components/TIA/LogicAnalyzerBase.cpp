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

#include "tiaraconfig.h"
#include "LogicAnalyzer.h"
#include "utl/io.h"
#include "TIA.h"
#include "MsgQueue.h"

namespace tiara {

void
LogicAnalyzer::_dump(Category category, std::ostream& os) const
{
    auto print = [&]() {

        for (int i = 0; i < beamtraps.elements(); i++) {

            auto bp = *beamtraps.guardNr(i);
            auto v = std::to_string(HI_WORD(bp.addr));
            auto h = std::to_string(LO_WORD(bp.addr));
            os << tab("Beamtrap " + std::to_string(i));
            os << "(" + v + "," + h + ")";

            if (!bp.enabled) os << " (Disabled)";
            else if (bp.ignore) os << " (Disabled for " << dec(bp.ignore) << " hits)";
            os << std::endl;
        }
    };

    if (category == Category::Config) {

        dumpConfig(os);
    }

    if (category == Category::Beamtraps) {

        if (beamtraps.elements()) {
            print();
        } else {
            os << "No beamtraps set" << std::endl;
        }
    }
}

i64
LogicAnalyzer::getOption(Opt option) const
{
    switch (option) {

        case Opt::LA_PROBE0:     return (i64)probe[0];
        case Opt::LA_PROBE1:     return (i64)probe[1];
        case Opt::LA_PROBE2:     return (i64)probe[2];
        case Opt::LA_PROBE3:     return (i64)probe[3];

        default:
            fatalError;
    }
}

void
LogicAnalyzer::checkOption(Opt opt, i64 value)
{
    switch (opt) {

        case Opt::LA_PROBE0:
        case Opt::LA_PROBE1:
        case Opt::LA_PROBE2:
        case Opt::LA_PROBE3:

            if (!ProbeEnum::isValid(value)) {
                throw CoreError(CoreError::OPT_INV_ARG, ProbeEnum::keyList());
            }
            return;

        default:
            throw CoreError(CoreError::OPT_UNSUPPORTED);
    }
}

void
LogicAnalyzer::setOption(Opt opt, i64 value)
{
    checkOption(opt, value);

    switch (opt) {

        case Opt::LA_PROBE0:     probe[0] = (Probe)value; break;
        case Opt::LA_PROBE1:     probe[1] = (Probe)value; break;
        case Opt::LA_PROBE2:     probe[2] = (Probe)value; break;
        case Opt::LA_PROBE3:     probe[3] = (Probe)value; break;

        default:
            fatalError;
    }
}

}
