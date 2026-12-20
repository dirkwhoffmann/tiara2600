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

#include "BasicTypes.h"

namespace tiara {

//
// Enumerations
//

enum class SrvState : long
{
    OFF,        // The server is inactive
    STARTING,   // The server is starting up
    LISTENING,  // The server is waiting for a client to connect
    CONNECTED,  // The server is connected to a client
    STOPPING,   // The server is shutting down
    ERROR       // The server is in an error state
};

#ifdef __cplusplus
struct SrvStateEnum : utl::Reflectable<SrvStateEnum, SrvState>
{
    static constexpr long minVal = 0;
    static constexpr long maxVal = long(SrvState::ERROR);

    static const char *prefix() { return "SRV"; }
    static const char *_key(SrvState value)
    {
        switch (value) {

            case SrvState::OFF:         return "OFF";
            case SrvState::STARTING:    return "STARTING";
            case SrvState::LISTENING:   return "LISTENING";
            case SrvState::CONNECTED:   return "CONNECTED";
            case SrvState::STOPPING:    return "STOPPING";
            case SrvState::ERROR:       return "ERROR";
        }
        return "???";
    }
};
#endif

enum class ServerProtocol : long
{
    DEFAULT
};

#ifdef __cplusplus
struct ServerProtocolEnum : utl::Reflectable<ServerProtocolEnum, ServerProtocol>
{
    static constexpr long minVal = 0;
    static constexpr long maxVal = long(ServerProtocol::DEFAULT);

    static const char *prefix() { return "SRVPROT"; }
    static const char *_key(ServerProtocol value)
    {
        switch (value) {

            case ServerProtocol::DEFAULT:   return "DEFAULT";
        }
        return "???";
    }

    static const char *help(ServerProtocol value) { return ""; }
};
#endif

//
// Structures
//

typedef struct
{
    // The socket port number of this server
    u16 port;

    // Indicates special operation modes (if not DEFAULT)
    ServerProtocol protocol;

    // If true, the lauch manager starts and stops the server automatically
    bool autoRun;

    // If true, transmitted packets are shown in RetroShell
    bool verbose;
}
ServerConfig;

}
