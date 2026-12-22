# Overview {#api_overview}

The whole public API hangs off a single object of class [tiara::Tiara](@ref tiara::Tiara). It has two kinds of members:

- **Functions** that act on the emulator as a whole: controlling the execution state, resetting, configuring, and synchronizing with the emulator thread. The most common tasks, such as attaching a cartridge or moving a joystick, are available here, too.
- **Sub-APIs**, one per hardware component or subsystem. They are public data members, so a call reads like `tiara.cpu.getInfo()` or `tiara.cartPort.attachCartridge(...)`. Sub-APIs may contain further sub-APIs, for example `tiara.cpu.breakpoints` or `tiara.controlPort1.joystick`.

All API classes are derived from [tiara::API](@ref tiara::API), which provides [suspend()](@ref tiara::API::suspend) and [resume()](@ref tiara::API::resume).

## Sub-APIs

| Member | Class | Purpose |
|:-------|:------|:--------|
| `atari` | [tiara::AtariAPI](@ref tiara::AtariAPI) | The machine as a whole: snapshots, workspaces, media files. |
| `mem` | [tiara::MemoryAPI](@ref tiara::MemoryAPI) | Memory configuration and state. |
| `cpu` | [tiara::CPUAPI](@ref tiara::CPUAPI) | CPU state, disassembler, breakpoints and watchpoints. |
| `pia` | [tiara::PIAAPI](@ref tiara::PIAAPI) | RAM, I/O ports, and timer. |
| `tia` | [tiara::TIAAPI](@ref tiara::TIAAPI) | The TIA graphics and sound chip. |
| `audioPort`, `videoPort` | [tiara::AudioPortAPI](@ref tiara::AudioPortAPI), [tiara::VideoPortAPI](@ref tiara::VideoPortAPI) | Audio and video output. |
| `controlPort1`, `controlPort2` | [tiara::ControlPortAPI](@ref tiara::ControlPortAPI) | The control ports with their joystick and paddles. |
| `cartPort` | [tiara::CartPortAPI](@ref tiara::CartPortAPI) | Cartridges. |
| `xray` | [tiara::XRayAPI](@ref tiara::XRayAPI) | The X-Ray visualizer. |
| `logicAnalyzer` | [tiara::LogicAnalyzerAPI](@ref tiara::LogicAnalyzerAPI) | The logic analyzer and its beam traps. |
| `retroShell` | [tiara::RetroShellAPI](@ref tiara::RetroShellAPI) | The command console. |
| `remoteManager` | [tiara::RemoteManagerAPI](@ref tiara::RemoteManagerAPI) | Remote servers (RetroShell, RPC, ...). |
| `defaults` (static) | [tiara::DefaultsAPI](@ref tiara::DefaultsAPI) | Persistent user defaults. Available without an emulator instance. |

## Conventions

| Pattern | Meaning |
|:--------|:--------|
| `get(Opt)` / `set(Opt, ...)`, `getConfig()` | Read and change the configuration. Options are identified by the enumeration [tiara::Opt](@ref tiara::Opt). |
| `getInfo()`, `getCachedInfo()`, `getMetrics()`, ... | Read the state of a component. |
| `foo()` / `fooAsync()` | Blocking and asynchronous flavor of a state-changing function. |

To be notified about events, register a message callback with [launch()](@ref tiara::Tiara::launch). The messages are listed in the enumeration [tiara::Msg](@ref tiara::Msg). The [Architecture](architecture.md) explains which thread may call what.

## Errors

API functions report failures by throwing exceptions derived from [utl::Error](@ref utl::Error).

| Exception | Meaning |
|:----------|:--------|
| [tiara::CoreError](@ref tiara::CoreError) | The request does not match the state of the emulator, e.g., an invalid option value. |
| [utl::IOError](@ref utl::IOError) | A file or folder could not be accessed. |
| [tiara::MediaError](@ref tiara::MediaError) | A cartridge or snapshot is missing, invalid, or not supported. |

```cpp
try {
    tiara.run();
} catch (const MediaError &e) {
    if (e.fault() == MediaError::CRT_NO_CARTRIDGE) { /* ask the user for a cartridge */ }
}
```
