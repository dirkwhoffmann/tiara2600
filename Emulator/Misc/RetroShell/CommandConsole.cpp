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

#include "config.h"
#include "Console.h"
#include "Emulator.h"
#include "Option.h"
#include "utl/io.h"

namespace tiara {

void
CommandConsole::_enter()
{
    msgQueue.put(MSG_RSH_DEBUGGER, false);

    // If the console is entered the first time...
    if (isEmpty()) {

        // Print the welcome message
        exec("welcome");
        *this << getPrompt();
    }
}

void
CommandConsole::_pause()
{

}

string
CommandConsole::getPrompt()
{
    return "tiara% ";
}

void
CommandConsole::welcome()
{
    storage << "Tiara RetroShell ";
    remoteManager.rshServer << "Tiara RetroShell Remote Server ";
    *this << Atari::build() << '\n';
    *this << '\n';
    *this << "Copyright (C) Dirk W. Hoffmann. www.dirkwhoffmann.de" << '\n';
    *this << "https://github.com/dirkwhoffmann/tiara2600" << '\n';
    *this << '\n';

    printHelp();
    *this << '\n';
}

void
CommandConsole::printHelp()
{
    storage << "Type 'help' or press 'TAB' twice for help.\n";
    storage << "Type '.' or press 'SHIFT+RETURN' to enter debug mode.";

    remoteManager.rshServer << "Type 'help' for help.\n";
    remoteManager.rshServer << "Type '.' to enter debug mode.";

    *this << '\n';
}

void
CommandConsole::pressReturn(bool shift)
{
    if (!shift && input.empty()) {

        retroShell.asyncExec("printhelp");

    } else {

        Console::pressReturn(shift);
    }
}

void
CommandConsole::initCommands(Command &root)
{
    Console::initCommands(root);

    //
    // Components
    //

    Command::currentGroup = "Components";

    //
    // Components (Atari)
    //

    auto cmd = registerComponent(atari);

    root.add({cmd, "defaults"},
             "Display the user defaults storage",
             [this](Arguments& argv, long value) {

        dump(emulator, Category::Defaults);
    });

    root.add({cmd, "power"}, { Arg::onoff },
             "Switch the A2600 on or off",
             [this](Arguments& argv, long value) {

        parseOnOff(argv[0]) ? atari.emulator.run() : atari.emulator.powerOff();
    });

    root.add({cmd, "reset"},
             "Perform a hard reset",
             [this](Arguments& argv, long value) {

        atari.hardReset();
    });

    root.add({cmd, "init"},
             "Initialize the emulator with factory defaults",
             [](Arguments& argv, long value) {

        // emulator.set(parseEnum<C64Model, C64ModelEnum>(argv[0]));
    });

    root.add({cmd, "diff"},
             "Reports all differences to the default configuration",
             [this](Arguments& argv, long value) {

        std::stringstream ss;
        atari.exportDiff(ss);
        printf("ss = %s\n", ss.str().c_str());
        retroShell << ss << '\n';
    });


    //
    // Components (Memory)
    //

    cmd = registerComponent(mem);




    //
    // Components (PIA)
    //

    cmd = registerComponent(pia);


    //
    // Components (TIA)
    //

    cmd = registerComponent(tia);

    root.add({cmd, "lock"}, { Arg::reg },
             "Write-protects or unprotects a register",
             [this](Arguments& argv, long value) {

        auto reg = parseEnum<TIARegister, TIARegisterEnum>(argv[0]);
        atari.set(OPT_TIA_REG_LOCK, atari.get(OPT_TIA_REG_LOCK) ^ (1LL << reg));
    });

    root.add({cmd, "watch"}, { Arg::reg },
             "Secures or unsecures a register with a watchpoint",
             [this](Arguments& argv, long value) {

        auto reg = parseEnum<TIARegister, TIARegisterEnum>(argv[0]);
        atari.set(OPT_TIA_REG_WATCH, atari.get(OPT_TIA_REG_WATCH) ^ (1LL << reg));
    });


    //
    // Components (Cartridge)
    //

    cmd = registerComponent(cartPort);

    root.add({cmd, "attach"}, { Arg::path },
             "Attaches a new cartridge",
             [this](Arguments& argv, long value) {

        cartPort.attachCartridge(argv.front());
    });

    root.add({cmd, "testcart"},
             "Attaches the built-in test cartridge",
             [this](Arguments& argv, long value) {

        cartPort.attachTestCartridge();
    });

    root.add({cmd, "detach"},
             "Detaches the current cartridge",
             [this](Arguments& argv, long value) {

        cartPort.detachCartridge();
    });

    
    //
    // Components (Logic Analyzer)
    //

    cmd = registerComponent(logicAnalyzer);

    root.add({cmd, "open"},
             "Opens the logic analyzer",
             [this](Arguments& argv, long value) {

        emulator.set(OPT_LA_ENABLE, true);
    });

    root.add({cmd, "close"},
             "Closes the logic analyzer",
             [this](Arguments& argv, long value) {

        emulator.set(OPT_LA_ENABLE, false);
    });


    //
    // Ports
    //

    Command::currentGroup = "Ports";


    //
    // Ports (Audio port)
    //

    cmd = registerComponent(audioPort);


    //
    // Ports (Video port)
    //

    cmd = registerComponent(videoPort);


    //
    // Peripherals
    //

    Command::currentGroup = "Peripherals";


    //
    // Peripherals (Monitor)
    //

    registerComponent(monitor);


    //
    // Peripherals (Joystick)
    //

    for (isize i = 0; i <= 1; i++) {

        if (i == 0) cmd = registerComponent(port1.joystick);
        if (i == 1) cmd = registerComponent(port2.joystick);

        root.add({cmd, "press"},
                 "Presses the joystick button",
                 [this](Arguments& argv, long value) {

            auto &port = (value == PORT_1) ? atari.port1 : atari.port2;
            port.joystick.trigger(PRESS_FIRE);

        }, i);

        root.add({cmd, "unpress"},
                 "Releases a joystick button",
                 [this](Arguments& argv, long value) {

            auto &port = (value == PORT_1) ? atari.port1 : atari.port2;
            port.joystick.trigger(RELEASE_FIRE);

        }, i);

        root.add({cmd, "pull"},
                 "Pulls the joystick");

        root.add({cmd, "pull", "left"},
                 "Pulls the joystick left",
                 [this](Arguments& argv, long value) {

            auto &port = (value == PORT_1) ? atari.port1 : atari.port2;
            port.joystick.trigger(PULL_LEFT);

        }, i);

        root.add({cmd, "pull", "right"},
                 "Pulls the joystick right",
                 [this](Arguments& argv, long value) {

            auto &port = (value == PORT_1) ? atari.port1 : atari.port2;
            port.joystick.trigger(PULL_RIGHT);

        }, i);

        root.add({cmd, "pull", "up"},
                 "Pulls the joystick up",
                 [this](Arguments& argv, long value) {

            auto &port = (value == PORT_1) ? atari.port1 : atari.port2;
            port.joystick.trigger(PULL_UP);

        }, i);

        root.add({cmd, "pull", "down"},
                 "Pulls the joystick down",
                 [this](Arguments& argv, long value) {

            auto &port = (value == PORT_1) ? atari.port1 : atari.port2;
            port.joystick.trigger(PULL_DOWN);

        }, i);

        root.add({cmd, "release"},
                 "Release a joystick axis");

        root.add({cmd, "release", "x"},
                 "Releases the x-axis",
                 [this](Arguments& argv, long value) {

            auto &port = (value == PORT_1) ? atari.port1 : atari.port2;
            port.joystick.trigger(RELEASE_X);

        }, i);

        root.add({cmd, "release", "y"},
                 "Releases the y-axis",
                 [this](Arguments& argv, long value) {

            auto &port = (value == PORT_1) ? atari.port1 : atari.port2;
            port.joystick.trigger(RELEASE_Y);

        }, i);
    }


    //
    // Peripherals (Paddles)
    //

    cmd = registerComponent(port1.paddle);
    cmd = registerComponent(port2.paddle);


    //
    // Miscellaneous
    //

    Command::currentGroup = "Miscellaneous";

    //
    // Miscellaneous (Host)
    //

    cmd = registerComponent(host);


    //
    // Miscellaneous (Remote server)
    //

    root.add({"server"}, "Remote connections");

    root.add({"server", ""},
             "Displays a server status summary",
             [this](Arguments& argv, long value) {

        dump(remoteManager, Category::State);
    });

    cmd = registerComponent(remoteManager.rshServer, root / "server");

    root.add({"server", cmd, "start"},
             "Starts the retro shell server",
             [this](Arguments& argv, long value) {

        remoteManager.rshServer.start();
    });

    root.add({"server", cmd, "stop"},
             "Stops the retro shell server",
             [this](Arguments& argv, long value) {

        remoteManager.rshServer.stop();
    });

    root.add({"server", cmd, "disconnect"},
             "Disconnects a client",
             [this](Arguments& argv, long value) {

        remoteManager.rshServer.disconnect();
    });
}

}
