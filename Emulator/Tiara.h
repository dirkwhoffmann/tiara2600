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
/// @file

#pragma once

#include "TiaraTypes.h"
#include "CoreError.h"
#include "MediaError.h"
#include "utl/io/IOError.h"
#include "MediaFile.h"
#include "Snapshot.h"
#include "Suspendable.h"
#include "PeddleDebuggerTypes.h"
#include <exception>
#include <filesystem>
#include <functional>

namespace tiara {

/* Threading
 *
 * Functions of this API are called from threads other than the emulator
 * thread. Requests that change the state of the emulator are carried out on
 * the emulator thread, in the order in which they arrive:
 *
 *   plain name : The function waits until the emulator thread has carried
 *                out the request and passes on failures as exceptions. It
 *                throws a CoreError (CoreError::NOT_LAUNCHED) if the
 *                emulator thread has not been launched (see launch()).
 *   "Async"    : The function queues the request and returns at once.
 *   input      : Joystick, paddle and RetroShell input is queued.
 *
 * Functions that only read the state of the emulator or export it to a file
 * (e.g., disassemble, saveSnapshot) access it directly. A thread can suspend
 * the emulator with suspend() and resume() to get a consistent view.
 */

/* Error handling
 *
 * Functions of this API report failures by throwing exceptions that are
 * derived from class Error:
 *
 *   CoreError  : The request does not match the state of the emulator, e.g.,
 *                an invalid option value or an emulator thread that cannot
 *                carry out the request (see CoreError).
 *   IOError    : A file could not be accessed.
 *   MediaError : A snapshot or cartridge is invalid or not supported, or no
 *                cartridge is attached.
 *
 * Functions that hand a request to the emulator thread asynchronously (the
 * ones with the suffix "Async" and the input events) cannot throw failures
 * that happen on the emulator thread.
 */

using peddle::Guard;
using peddle::DasmStyle;
using peddle::DasmNumberFormat;
using peddle::RecordedInstruction;

//
// Base class for all APIs
//

class API : public Suspendable {

public:

    class Emulator *emu = nullptr;

    API() { }
    API(Emulator *emu) : emu(emu) { }

    /** @brief  Suspends the emulator thread
     *
     *  See the \ref tiara::Suspendable "Suspendable" class for a detailed
     *  description of the suspend-resume mechanism.
     */
    void suspend() override;

    /** @brief  Resumes the emulator thread after a call to suspend()
     */
    void resume() override;

protected:

    bool isUserThread() const;
};

/** Memory Debugger API
 */
struct MemoryDebuggerAPI : API {

    class Memory *mem = nullptr;

    /** @brief  Returns a string of characters for a portion of memory.
     *
     *  Unmapped memory (MemType::NONE) is shown as nothing.
     *
     *  @param  src     The memory type the bytes are read from.
     *  @param  addr    First address to dump.
     *  @param  bytes   Number of bytes to dump.
     */
    string ascDump(MemType src, u16 addr, isize bytes) const;

    /** @brief  Returns a string of numbers for a portion of memory.
     *
     *  hexDump() shows the bytes as hexadecimal numbers, decDump() as decimal
     *  numbers, and memDump() as hexadecimal numbers followed by characters.
     *  Each group of 'sz' bytes forms one number and is followed by a space.
     *  Unmapped memory (MemType::NONE) is shown as '--'.
     *
     *  @param  src     The memory type the bytes are read from.
     *  @param  addr    First address to dump.
     *  @param  bytes   Number of bytes to dump.
     *  @param  sz      Group size in bytes (1, 2, or 4).
     */
    string hexDump(MemType src, u16 addr, isize bytes, isize sz = 1) const;
    string decDump(MemType src, u16 addr, isize bytes, isize sz = 1) const;
    string memDump(MemType src, u16 addr, isize bytes, isize sz = 1) const;
};

/** Memory API
 */
struct MemoryAPI : API {

    class Memory *mem = nullptr;

    /** @brief  Memory debugger
     */
    MemoryDebuggerAPI debugger;

    /** @brief  Returns the component's current configuration.
     */
    const MemConfig &getConfig() const;

    /** @brief  Returns the component's current state.
     */
    const MemInfo &getInfo() const;
    const MemInfo &getCachedInfo() const;

    /** @brief Reads a byte from memory
     */
    u8 peek(u16 addr) const;

    /** @brief Writes a byte into memory
     */
    void poke(u16 addr, u8 val);


    /** @brief Experimental
     */
    void drawHeatmap(u32 *buffer, isize width, isize height) const;

};

/** Guards API
 */
struct GuardsAPI : public API {

    class GuardList *guards = nullptr;

    /** @brief  Returns the number of guards in the guard list.
     */
    isize elements() const;

    /** @brief  Returns information about a guard.
     *  @param  nr      Number of the guard in the guard list
     */
    std::optional<GuardInfo> guardNr(isize nr) const;

    /** @brief  Returns information about a guard.
     *  @param  target  The target of the guard to query
     */
    std::optional<GuardInfo> guardAt(u32 target) const;

    /** @brief  Sets a guard.
     *  @param  target  The observed target. For breakpoints and watchpoints,
     *                  the target is a memory address. For catchpoints, the
     *                  target is a vector number (interrupts or traps).
     *  @param  ignores If a value greater zero is given, the guard has to
     *                  to be hit the specified number of times until program
     *                  execution is paused.
     */
    void setAt(u32 target, isize ignores = 0);
    /// Asynchronous version of setAt(): queues the request and returns at once.
    void setAtAsync(u32 target, isize ignores = 0);

    /** @brief  Relocates a guard.
     *  @param  nr      Number of the guard in the guard list
     *  @param  target  New target
     */
    void moveTo(isize nr, u32 target);
    /// Asynchronous version of moveTo(): queues the request and returns at once.
    void moveToAsync(isize nr, u32 target);

    /** @brief  Deletes a guard.
     *  @param  nr      Number of the guard in the guard list
     */
    void remove(isize nr);
    /// Asynchronous version of remove(): queues the request and returns at once.
    void removeAsync(isize nr);

    /** @brief  Deletes a guard.
     *  @param  target  The target of the guard to be deleted.
     */
    void removeAt(u32 target);
    /// Asynchronous version of removeAt(): queues the request and returns at once.
    void removeAtAsync(u32 target);

    /** @brief  Deletes all guards.
     */
    void removeAll();
    /// Asynchronous version of removeAll(): queues the request and returns at once.
    void removeAllAsync();

    /** @brief  Enables a guard.
     *  @param  nr      Number of the guard in the guard list
     */
    void enable(isize nr);
    /// Asynchronous version of enable(): queues the request and returns at once.
    void enableAsync(isize nr);

    /** @brief  Enables a guard.
     *  @param  target  The target of the guard to be deleted
     */
    void enableAt(u32 target);
    /// Asynchronous version of enableAt(): queues the request and returns at once.
    void enableAtAsync(u32 target);

    /** @brief  Enables all guards.
     */
    void enableAll();
    /// Asynchronous version of enableAll(): queues the request and returns at once.
    void enableAllAsync();

    /** @brief  Disables a guard.
     *  @param  nr      Number of the guard in the guard list
     */
    void disable(isize nr);
    /// Asynchronous version of disable(): queues the request and returns at once.
    void disableAsync(isize nr);

    /** @brief  Disables a guard.
     *  @param  target  The target of the guard to be deleted
     */
    void disableAt(u32 target);
    /// Asynchronous version of disableAt(): queues the request and returns at once.
    void disableAtAsync(u32 target);

    /** @brief  Disables all guards.
     */
    void disableAll();
    /// Asynchronous version of disableAll(): queues the request and returns at once.
    void disableAllAsync();
    void toggle(isize nr);
    /// Asynchronous version of toggle(): queues the request and returns at once.
    void toggleAsync(isize nr);

};

/** CPU Debugger API
 */
struct CPUDebuggerAPI : API {

    class CPU *cpu = nullptr;

    /** @brief  Returns the number of instructions in the record buffer.
     *
     *  @note   The record buffer is only filled in track mode. To save
     *          computation time, the GUI enables track mode when the CPU
     *          inspector is opened and disables track mode when it is
     *          closed.
     */
    isize loggedInstructions() const;

    /** @brief  Empties the record buffer.
     */
    void clearLog();

    /** @brief  Returns an entry from the record buffer.
     *
     *  @param  nr      Index of the instruction in the record buffer
     */
    RecordedInstruction logEntry(isize nr) const;

    /** @brief  Determines how the disassembler displays numbers.
     *
     *  @param  instrFormat Format for numbers inside instructions
     *  @param  dataFormat  Format for printed data values
     */
    void setNumberFormat(DasmNumberFormat instrFormat, DasmNumberFormat dataFormat);

    /** @brief  Disassembles an instruction.
     *
     *  @param  addr    Address of the instruction to disassemble
     *  @param  fmt     String defining the output format. The directives are
     *                  %p (address), %b (instruction bytes), %i (instruction),
     *                  and %f (flags, recorded instructions only).
     *  @param  len     If given, receives the length of the instruction in bytes.
     *  @return The disassembled text.
     *
     *  @throw  CoreError (CoreError::OPT_INV_ARG) if the format is invalid.
     */
    string disassemble(u16 addr, const string &fmt, isize *len = nullptr) const;

    /** @brief  Disassembles an instruction using a specific output style.
     */
    string disassemble(u16 addr, const string &fmt, const DasmStyle &style, isize *len = nullptr) const;

    /** @brief  Disassembles an instruction from the record buffer.
     *
     *  @param  nr      Index of the instruction in the record buffer
     *  @param  fmt     String defining the output format (see disassemble())
     *  @param  len     If given, receives the length of the instruction in bytes.
     */
    string disassembleRecorded(isize nr, const string &fmt, isize *len = nullptr) const;

    /** @brief  Disassembles a recorded instruction using a specific output style.
     */
    string disassembleRecorded(isize nr, const string &fmt, const DasmStyle &style, isize *len = nullptr) const;
};

/** CPU API
 */
struct CPUAPI : API {

    class CPU *cpu = nullptr;

    /** @brief  CPU debugger
     */
    CPUDebuggerAPI debugger;

    /** @brief  Breakpoints
     */
    GuardsAPI breakpoints;

    /** @brief  Watchpoints
     */
    GuardsAPI watchpoints;

    /** @brief  Returns the component's current state.
     */
    const CPUInfo &getInfo() const;
    const CPUInfo &getCachedInfo() const;
};


/** PIA API
 */
struct PIAAPI : API {

    class PIA *pia = nullptr;

    /** @brief  Returns the component's current configuration.
     */
    const PIAConfig &getConfig() const;

    /** @brief  Returns the component's current state.
     */
    const PIAInfo &getInfo() const;
    const PIAInfo &getCachedInfo() const;

    /** @brief  Returns statistical information about the components.
     */
    const PIAMetrics &getMetrics() const;
    const PIAMetrics &getCachedMetrics() const;
};


/** TIA API
 */
struct TIAAPI : API {

    class TIA *tia = nullptr;

    /** @brief  Provides details about the currently selected TIA chip.
     */
    const TIATraits &getTraits() const;

    /** @brief  Returns the component's current configuration.
     */
    const TIAConfig &getConfig() const;

    /** @brief  Returns the component's current state.
     */
    const TIAInfo &getInfo() const;
    const TIAInfo &getCachedInfo() const;

    /** @brief  Returns statistical information about the components.
     */
    const TIAMetrics &getMetrics() const;
    const TIAMetrics &getCachedMetrics() const;

    /** @brief  Returns the RGBA value of a color
     */
    u32 getColor(isize nr) const;

    /** @brief  Returns the RGBA value of a color from a color palette.
     */
    u32 getColor(isize nr, Palette palette) const;

    /** @brief  Write-protects a register.
     */
    void lockReg(TIARegister reg);

    /** @brief  Removes a write-protection from a register.
     */
    void unlockReg(TIARegister reg);

    /** @brief  Toggles the write-protection status of a register.
     */
    void toggleRegLock(TIARegister reg);

    /** @brief  Sets a watchpoint to a register.
     */
    void watchReg(TIARegister reg);

    /** @brief  Removes a watchpoint from a register.
     */
    void unwatchReg(TIARegister reg);

    /** @brief  Toggles the watchpoint status of a register.
     */
    void toggleRegWatch(TIARegister reg);
};


/** Audio Port Public API
 */
struct AudioPortAPI : API {

    class AudioPort *audioPort = nullptr;

    /** @brief  Returns the component's current configuration.
     */
    const AudioPortConfig &getConfig() const;

    /** @brief  Returns the component's current state.
     */
    const AudioPortInfo &getInfo() const;
    const AudioPortInfo &getCachedInfo() const;

    /** @brief  Returns statistical information about the component.
     */
    const AudioPortMetrics &getMetrics() const;
    const AudioPortMetrics &getCachedMetrics() const;


    /// @}
    /// @name Retrieving audio data
    /// @{

    /** @brief  Extracts a number of mono samples from the audio buffer
     *  Internally, the audio port maintains a ringbuffer storing stereo
     *  audio samples. When this function is used, both internal stream are
     *  added together and written to to the destination buffer.
     *  @param  buffer  Pointer to the destination buffer
     *  @param  n       Number of sound samples to copy.
     *  @return         Number of actually copied sound sound samples.
     */
    isize copyMono(float *buffer, isize n);

    /** @brief  Extracts a number of stereo samples from the audio buffer.
     *  @param  left    Pointer to the left channel's destination buffer.
     *  @param  right   Pointer to the right channel's destination buffer.
     *  @param  n       Number of sound samples to copy.
     *  @return         Number of actually copied sound sound samples.
     */
    isize copyStereo(float *left, float *right, isize n);

    /** @brief  Extracts a number of stereo samples from the audio buffer.
     *  This function has to be used if a stereo stream is managed in a
     *  single destination buffer. The samples of both channels will be
     *  interleaved, that is, a sample for the left channel will be
     *  followed by a sample of the right channel and vice versa.
     *  @param  buffer  Pointer to the destinationleft buffer.
     *  @param  n       Number of sound samples to copy.
     *  @return         Number of actually copied sound sound samples.
     */
    isize copyInterleaved(float *buffer, isize n);

    /// @}
    /// @name Visualizing waveforms
    /// @{

    /** @brief  Draws a visual representation of the waveform.
     *  The Mac app uses this function to visualize the contents of the
     *  audio buffer in one of it's inspector panels. */
    float draw(u32 *buffer, isize width, isize height,
               float maxAmp, u32 color, isize source = -1) const;
    /// @}

};


/** Video Port Public API
 */
struct VideoPortAPI : API {

    class VideoPort *videoPort = nullptr;

    /** @brief  Returns the component's current configuration.
     */
    const VideoPortConfig &getConfig() const;

    /// @name Retrieving video data
    /// @{

    /** @brief  Returns a pointer to the most recent stable texture
     *
     * The texture dimensions are given by constants tiara::Texture::width
     * and tiara::Texture::height texels. Each texel is represented by a
     * 32 bit color value.
     */
    const u32 *getTexture() const;

    /** @brief  Returns a pointer to the most recent stable X-Ray texture
     *
     * The texture has the same format as the emulator texture. Black texels
     * are not affected by X-Ray.
     */
    const u32 *getXrayTexture() const;

    /// @}

};


/** X-Ray Public API
 */
struct XRayAPI : API {

    class XRay *xray = nullptr;

    /** @brief  Returns the component's current configuration.
     */
    const XRayConfig &getConfig() const;
};


/** Logic Analyzer Public API
 */
struct LogicAnalyzerAPI : API {

    class LogicAnalyzer *logicAnalyzer = nullptr;

    GuardsAPI beamtraps;

    /** @brief Returns the recorded data for a particular line
     */
    const LaSignals *getData(isize line) const;
};


/** Joystick Public API
 */
struct JoystickAPI : API {

    class Joystick *joystick = nullptr;

    /** @brief  Returns the component's current configuration.
     */
    const JoystickConfig &getConfig() const;

    /** @brief  Returns the component's current state.
     */
    const JoystickInfo &getInfo() const;
    const JoystickInfo &getCachedInfo() const;

    /** @brief  Triggers a gamepad event.
     *
     *  The event is put into the command queue and processed by the emulator
     *  thread.
     */
    void trigger(GamePadAction event);
};


/** Paddle Public API
 */
struct PaddleAPI : API {

    class Paddle *paddle = nullptr;

    /** @brief  Returns the component's current state.
     */
    const PaddleInfo &getInfo() const;
    const PaddleInfo &getCachedInfo() const;

    /** Feeds a coordinate into the shake detector.
     *
     *  The shake detector keeps track of the transmitted coordinates and
     *  scans for rapid movements caused by shaking the mouse.
     *
     *  @param x    Current horizontal mouse position.
     *  @param y    Current vertical mouse position.
     *  @return     true iff a shaking mouse has been detected.
     */
    bool detectShakeXY(double x, double y);

    /** Feeds a coordinate into the shake detector.
     *
     *  The shake detector keeps track of the transmitted coordinates and
     *  scans for rapid movements caused by shaking the mouse.
     *
     *  @param dx   Current horizontal mouse position, relative to the
     *              previous position.
     *  @param dy   Current vertical mouse position, relative to the
     *              previous position.
     *  @return     true iff a shaking mouse has been detected.
     */
    bool detectShakeDxDy(double dx, double dy);
};


/** Control Port API
 */
struct ControlPortAPI : API {

    class ControlPort *controlPort = nullptr;

    /** @brief  Custom API of the joystick connected to this port
     */
    JoystickAPI joystick;

    /** @brief  Custom API of the paddle connected to this port
     */
    PaddleAPI paddle;
};


/** Cartridge Port Public API
 */
struct CartPortAPI : API {

    class CartPort *cartPort = nullptr;

    /// @name Analyzing cartridges
    /// @{

    /** @brief  Returns the traits of the attached cartridge.
     */
    CartTraits getCartridgeTraits() const;

    /// @}
    /// @name Attaching and detaching cartridges
    /// @{

    /** @brief  Attaches a cartridge.
     *
     *  @param  path    Path to the cartridge image.
     *  @param  reset   Indicates whether the console should be reset.
     */
    void attachCartridge(const std::filesystem::path &path, bool reset = true);

    /** @brief  Asynchronous version of attachCartridge(): queues the request and returns at once.
     *
     *  A failure is not reported. Use the blocking version if the result matters.
     */
    void attachCartridgeAsync(const std::filesystem::path &path, bool reset = true);

    /** @brief  Attaches a cartridge, provided by a MediaFile object.
     */
    void attachCartridge(const MediaFile &file, bool reset = true);

    /** @brief  Attaches the built-in test cartridge.
     */
    void attachTestCartridge(bool reset = true);

    /** @brief  Removes the attached cartridge.
     */
    void detachCartridge();

    /** @brief  Reverts the cartridge type to the detected one.
     */
    void revertCartType();

    /// @}
};

/** RemoteManager Public API
 */
struct RemoteManagerAPI : public API {

    class RemoteManager *remoteManager = nullptr;

    /// @name Analyzing the emulator
    /// @{

    /** @brief  Returns the component's current state.
     */
    const RemoteManagerInfo &getInfo() const;
    const RemoteManagerInfo &getCachedInfo() const;

    /// @}
};


/** RetroShell Public API
 */
struct RetroShellAPI : API {

    class RetroShell *retroShell = nullptr;

    /// @name Querying the console
    /// @{
    ///
    /** @brief  Returns a pointer to the text buffer.
     *  The text buffer contains the complete contents of the console. It
     *  will be expanded when new output is generated. When the buffer
     *  grows too large, old contents is cropped.
     */
    string text() const;

    /** @brief  Returns the relative cursor position.
     *  The returned value is relative to the end of the input line. A value
     *  of 0 indicates that the cursor is at the rightmost position, that
     *  is, one character after the last character of the input line. If the
     *  cursor is at the front of the input line, the value matches the
     *  length of the input line.
     */
    isize cursorRel();

    /// @}
    /// @name Typing characters and strings
    /// @{

    /** @brief  Informs RetroShell that a key has been typed.
     *  @param  key     The pressed key
     *  @param  shift   Status of the shift key
     */
    void press(RSKey key, bool shift = false);

    /** @brief  Informs RetroShell that a key has been typed.
     *  @param  c       The pressed key
     */
    void press(char c);

    /** @brief  Informs RetroShell that multiple keys have been typed.
     *  @param  s       The typed text
     */
    void press(const string &s);

    /// @}
    /// @name Controlling the output stream
    /// @{

    /** @brief  Assign an additional output stream.
     *  In addition to writing the RetroShell output into the text buffer,
     *  RetroShell will write the output into the provides stream.
     */
    void setStream(std::ostream &os);

    /// @}
    /// @name Executing scripts
    /// @{

    /** @brief  Executes a script.
     *  The script is executes asynchroneously. However, RetroShell will
     *  send messages back to the GUI thread to inform about the execution
     *  state. After the last script command has been executed,
     *  MSG\_SCRIPT\_DONE is sent. If shell execution has been aborted due
     *  to an error, MSG\_SCRIPT\_ABORT is sent.
     */
    void execScript(std::stringstream &ss);
    void execScript(const std::ifstream &fs);
    void execScript(const string &contents);
    void execScript(const MediaFile &file);

    /// @}
};

/** The user's defaults storage
 *
 *  The defaults storage manages all configuration settings that persist across
 *  multiple application launches. It provides the following functionality:
 *
 *  - **Loading and saving the storage data**
 *
 *    You can persist the user's defaults storage in a file, a stream, or a
 *    string stream.
 *
 *  - **Reading and writing key-value pairs**
 *
 *    The return value is read from the user's defaults storage for registered
 *    keys. For unknown keys, an exception is thrown.
 *
 *  - **Registerung fallback values**
 *
 *    The fallback value is used for registered keys with no custom value set.
 *
 *    @note Setting a fallback value for an unknown key is permitted. In this
 *    case, a new key is registered together with the provided default value.
 *    The GUI utilizes this feature to register additional keys, such as keys
 *    storing shader-relevant parameters that are irrelevant to the emulation
 *    core.
 */
struct DefaultsAPI : API {

    class Defaults *defaults = nullptr;

    DefaultsAPI(Defaults *defaults) : defaults(defaults) { }
    
    ///
    /// @{
    /// @name Loading and saving the key-value storage

public:

    /** @brief  Loads a storage file from disk
     *  @throw  IOError (IOError::FILE_NOT_FOUND)
     *  @throw  CoreError (CoreError::SYNTAX)
     */
    void load(const std::filesystem::path &path);

    /** @brief  Loads a storage file from a stream
     *  @throw  CoreError (CoreError::SYNTAX)
     */
    void load(std::ifstream &stream);

    /** @brief  Loads a storage file from a string stream
     *  @throw  CoreError (CoreError::SYNTAX)
     */
    void load(std::stringstream &stream);

    /** @brief  Saves a storage file to disk
     *  @throw  IOError (IOError::FILE_CANT_WRITE)
     */
    void save(const std::filesystem::path &path);

    /** @brief  Saves a storage file to stream
     */
    void save(std::ofstream &stream);

    /** @brief  Saves a storage file to a string stream
     */
    void save(std::stringstream &stream);


    /// @}
    /// @{
    /// @name Reading key-value pairs

public:

    /** @brief  Queries a key-value pair.
     *  @param  key     The key.
     *  @result The value as a string.
     *  @throw  CoreError (CoreError::INVALID_KEY)
     */
    string getRaw(const string &key) const;

    /** @brief  Queries a key-value pair.
     *  @param  key     The key.
     *  @result The value as an integer. 0 if the value cannot not be parsed.
     *  @throw  CoreError (CoreError::INVALID_KEY)
     */
    i64 get(const string &key) const;

    /** @brief  Queries a key-value pair.
     *  @param  option  A config option whose name is used as the prefix of the key.
     *  @param  nr      Optional number that is appened to the key as suffix.
     *  @result The value as an integer.
     *  @throw  CoreError (CoreError::INVALID_KEY)
     */
    i64 get(Opt option, isize nr = 0) const;

    /** @brief  Queries a fallback key-value pair.
     *  @param  key     The key.
     *  @result The value as a string.
     *  @throw  CoreError (CoreError::INVALID_KEY)
     */
    string getFallbackRaw(const string &key) const;

    /** @brief  Queries a fallback key-value pair.
     *  @param  key     The key.
     *  @result The value as an integer. 0 if the value cannot not be parsed.
     *  @throw  CoreError (CoreError::INVALID_KEY)
     */
    i64 getFallback(const string &key) const;

    /** @brief  Queries a fallback key-value pair.
     *  @param  option  A config option whose name is used as the key.
     *  @param  nr      Optional number that is appened to the key as suffix.
     *  @result The value as an integer.
     *  @throw  CoreError (CoreError::INVALID_KEY)
     */
    i64 getFallback(Opt option, isize nr = 0) const;


    /// @}
    /// @{
    /// @name Writing key-value pairs

    /** @brief  Writes a key-value pair into the user storage.
     *  @param  key     The key, given as a string.
     *  @param  value   The value, given as a string.
     *  @throw  CoreError (CoreError::INVALID_KEY)
     */
    void set(const string &key, const string &value);

    /** @brief  Writes a key-value pair into the user storage.
     *  @param  opt     The option's name forms the prefix of the keys.
     *  @param  value   The value, given as a string.
     *  @throw  CoreError (CoreError::INVALID_KEY)
     */
    void set(Opt opt, const string &value);

    /** @brief  Writes multiple key-value pairs into the user storage.
     *  @param  opt     The option's name forms the prefix of the keys.
     *  @param  value   The value for all pairs, given as a string.
     *  @param  objids  The keys are parameterized by adding the vector values as suffixes.
     *  @throw  CoreError (CoreError::INVALID_KEY)
     */
    void set(Opt opt, const string &value, std::vector<isize> objids);

    /** @brief  Writes a key-value pair into the user storage.
     *  @param  opt     The option's name forms the prefix of the keys.
     *  @param  value   The value, given as an integer.
     *  @throw  CoreError (CoreError::INVALID_KEY)
     */
    void set(Opt opt, i64 value);

    /** @brief  Writes multiple key-value pairs into the user storage.
     *  @param  opt     The option's name forms the prefix of the keys.
     *  @param  value   The value for all pairs, given as an integer.
     *  @param  objids  The keys are parameterized by adding the vector values as suffixes.
     *  @throw  CoreError (CoreError::INVALID_KEY)
     */
    void set(Opt opt, i64 value, std::vector<isize> objids);

    /** @brief  Writes a key-value pair into the fallback storage.
     *  @param  key     The key, given as a string.
     *  @param  value   The value, given as a string.
     */
    void setFallback(const string &key, const string &value);

    /** @brief  Writes a key-value pair into the fallback storage.
     *  @param  opt     The option's name forms the prefix of the keys.
     *  @param  value   The value, given as an integer.
     *  @throw  CoreError (CoreError::INVALID_KEY)
     */
    void setFallback(Opt opt, const string &value);

    /** @brief  Writes multiple key-value pairs into the fallback storage.
     *  @param  opt     The option's name forms the prefix of the keys.
     *  @param  value   The shared value for all pairs, given as a string.
     *  @param  objids  The keys are parameterized by adding the vector values as suffixes.
     */
    void setFallback(Opt opt, const string &value, std::vector<isize> objids);

    /** @brief  Writes a key-value pair into the fallback storage.
     *  @param  opt     The option's name forms the prefix of the keys.
     *  @param  value   The value, given as an integer.
     *  @throw  CoreError (CoreError::INVALID_KEY)
     */
    void setFallback(Opt opt, i64 value);

    /** @brief  Writes multiple key-value pairs into the fallback storage.
     *  @param  opt     The option's name forms the prefix of the keys.
     *  @param  value   The shared value for all pairs, given as an integer.
     *  @param  objids  The keys are parameterized by adding the vector values as suffixes.
     */
    void setFallback(Opt opt, i64 value, std::vector<isize> objids);


    /// @}
    /// @{
    /// @name Deleting key-value pairs

    /** @brief  Deletes all key-value pairs.
     */
    void remove();

    /** @brief  Deletes a key-value pair
     *  @param  key     The key of the key-value pair.
     *  @throw  CoreError (CoreError::INVALID_KEY)
     */
    void remove(const string &key);

    /** @brief  Deletes a key-value pair
     *  @param  option  The option's name forms the key.
     *  @throw  CoreError (CoreError::INVALID_KEY)
     */
    void remove(Opt option);

    /** @brief  Deletes multiple key-value pairs.
     *  @param  option  The option's name forms the prefix of the keys.
     *  @param  objids  The keys are parameterized by adding the vector values as suffixes.
     *  @throw  CoreError (CoreError::INVALID_KEY)
     */
    void remove(Opt option, std::vector <isize> objids);

    /// @}
};


/** Atari API
 */
struct AtariAPI : public API {

    class Atari *atari = nullptr;

    /// @name Analyzing the emulator
    /// @{

    /** @brief  Returns the component's current state.
     */
    const AtariInfo &getInfo() const;
    const AtariInfo &getCachedInfo() const;

    /// @}
    /// @name Auto-inspecting components
    /// @{

    /** @brief  Gets the current auto-inspection mask
     *  The GUI utilizes Auto-Inspection to display life updates of the internal
     *  emulator state in the Inspector panel. As soon as an auto-inspection
     *  mask is set, the emulator caches the internal states of the inspected
     *  components at periodic intervals. The inspected components are
     *  specified as a bit mask.
     *
     *  @return A bit mask indicating the components under inspection
     */
    u64 getAutoInspectionMask() const;

    /** @brief  Sets the current auto-inspection mask
     *
     *  @example The following call enables auto-inspections for the PIA chip
     *  and the CPU: setAutoInspectionMask(1 << Class::PIA | 1 << Class::CPU);
     *
     *  @param  mask A bit mask indicating the components under inspection
     */
    void setAutoInspectionMask(u64 mask);


    /// @}
    /// @name Handling snapshots
    /// @{

    /** @brief  Takes a snapshot
     *
     *  @param  compressor  The compression method to apply.
     */
    std::unique_ptr<Snapshot> takeSnapshot(utl::Compressor compressor);

    /** @brief  Loads a snapshot into the emulator.
     *
     *  @throw  Error if the snapshot cannot be loaded.
     */
    void loadSnapshot(const Snapshot &snapshot);

    /** @brief  Loads a snapshot from a file.
     *
     *  @throw  Error if the file cannot be read or loaded.
     */
    void loadSnapshot(const std::filesystem::path &path);

    /** @brief  Asynchronous version of loadSnapshot(): queues the request and returns at once.
     *
     *  On success, Msg::SNAPSHOT_RESTORED is sent. A failure is not reported.
     */
    void loadSnapshotAsync(const std::filesystem::path &path);

    /** @brief  Takes a snapshot and saves it to a file.
     *
     *  @throw  Error if the file cannot be written.
     */
    void saveSnapshot(const std::filesystem::path &path, utl::Compressor compressor) const;

    /// @}
};


/** Public API
 *
 * This class declares the emulator's public API. It consists of functions
 * controlling the execution state, such as running or pausing the emulator, as
 * well as functions configuring the various components. The class contains
 * separate sub-APIs for the subcomponents of the emulator. For example, a
 * TIA API provides additional functions that interact directly with the
 * TIA chip.
 */
class Tiara : public API {

    //
    // Static methods
    //

public:

    /** @brief  Returns a version string for this release.
     */
    static string version();

    /** @brief  eturns a build-number string for this release.
     */
    static string build();

    /** @brief  Returns a version string for the snapshot format.
     */
    static string snapshotVersion();


    //
    // Initializing
    //

public:

    Tiara();
    ~Tiara();

    /** @brief  Returns the component's current state.
     */
    const EmulatorInfo &getInfo() const;
    const EmulatorInfo &getCachedInfo() const;

    /** @brief  Returns statistical information about the components.
     */
    const EmulatorMetrics &getMetrics() const;

    /// @}
    /// @name Querying the emulator state
    /// @{

    /** @brief  Returns true iff the emulator if the emulator is powered on.
     */
    bool isPoweredOn() const;

    /** @brief  Returns true iff the emulator if the emulator is powered off.
     */
    bool isPoweredOff() const;

    /** @brief  Returns true iff the emulator is in paused state.
     */
    bool isPaused() const;

    /** @brief  Returns true iff the emulator is running.
     */
    bool isRunning() const;

    /** @brief  Returns true iff the emulator has been suspended.
     */
    bool isSuspended() const;

    /** @brief  Returns true iff the emulator has shut down.
     */
    bool isHalted() const;

    /** @brief  Returns true iff warp mode is active.
     */
    bool isWarping() const;

    /** @brief  Returns true iff the emulator runs in track mode.
     */
    bool isTracking() const;

    /** @brief  Checks if the emulator is runnable.
     *  The function checks if a cartridge is attached. On success, the
     *  function returns. Otherwise, an exception is thrown.
     *
     *  @throw  MediaError (MediaError::CRT_NO_CARTRIDGE)
     */
    void checkReady() const;


    /// @}
    /// @name Controlling the emulator state
    /// @{

    /** @brief  Switches the emulator on
     *
     *  Powering on the emulator changes the interal state to #STATE\_PAUSED,
     *  the same state that is entered when the user hits the pause button.
     *  Calling this function on an already powered-on emulator has no effect.
     *  */
    void powerOn();
    /// Asynchronous version of powerOn(): queues the request and returns at once.
    void powerOnAsync();

    /** @brief  Switches the emulator off
     *
     *  Powering off the emulator changes the interal state of #STATE\_OFF.
     *  Calling this function on an already powered-off emulator has no effect.
     */
    void powerOff();
    /// Asynchronous version of powerOff(): queues the request and returns at once.
    void powerOffAsync();

    /** @brief  Starts emulation
     *
     *  Running the emulator changes the internal state to #STATE\_RUNNING,
     *  which is the normal operation state. Frames are computed at normal
     *  pace, if warp mode is switched off, or as fast as possible, if warp
     *  mode is switched on. If this function is called for a powere-off
     *  emulator, an implicit call to powerOn() will be performed.
     */
    void run();
    /// Asynchronous version of run(): queues the request and returns at once.
    void runAsync();

    /** @brief   Pauses emulation
     *
     * Pausing the emulator changes the interal state from #STATE\_RUNNING
     * to #STATE\_PAUSED after completing the curent frame. The emulator
     * enteres a frozes state where no more frames are computed.
     */
    void pause();
    /// Asynchronous version of pause(): queues the request and returns at once.
    void pauseAsync();

    /** @brief   Terminates the emulator thread
     *
     *  Halting the emulator changes the internal state to #STATE\_HALTED.
     *  This state is part of the shutdown procedure and never entered during
     *  normal operation.
     */
    void halt();

    /** @brief  Performs a hard reset
     *
     *  A hard reset affects all components. The effect is similar to
     *  switching power off and on.
     */
    void hardReset();
    /// Asynchronous version of hardReset(): queues the request and returns at once.
    void hardResetAsync();

    /** @brief  Performs a soft reset
     *
     *  A soft reset emulates pressing the reset switch of the console.
     */
    void softReset();
    /// Asynchronous version of softReset(): queues the request and returns at once.
    void softResetAsync();

    /** @brief  Enables warp mode.
     */
    void warpOn(isize source = 0);
    /// Asynchronous version of warpOn(): queues the request and returns at once.
    void warpOnAsync(isize source = 0);

    /** @brief  Disables warp mode.
     */
    void warpOff(isize source = 0);
    /// Asynchronous version of warpOff(): queues the request and returns at once.
    void warpOffAsync(isize source = 0);

    /** @brief  Enables track mode.
     */
    void trackOn(isize source = 0);
    /// Asynchronous version of trackOn(): queues the request and returns at once.
    void trackOnAsync(isize source = 0);

    /** @brief  Disables track mode.
     */
    void trackOff(isize source = 0);
    /// Asynchronous version of trackOff(): queues the request and returns at once.
    void trackOffAsync(isize source = 0);


    /// @}
    /// @name Single-stepping
    /// @{

    void stepCycle();
    /// Asynchronous version of stepCycle(): queues the request and returns at once.
    void stepCycleAsync();

    /** @brief  Steps a single instruction
     *
     *  If the emulator is paused, calling this functions steps the CPU for
     *  a single instruction. Otherwise, calling this function
     *  has no effect. The CPU debugger utilizes this function to implement single
     *  stepping.
     */
    void stepInto();
    /// Asynchronous version of stepInto(): queues the request and returns at once.
    void stepIntoAsync();

    /** @brief  Steps over the current instruction
     *
     *  If the emulator is paused, calling this functions runs the emulator
     *  until the instruction following the current
     *  instruction has been reached. Otherwise, calling this function
     *  has no effect. The CPU debugger utilizes this function to implement single
     *  stepping.
     *
     *  stepOver() acts like stepInto() except for branching instructions.
     *  For instance, if the current instruction is a `JSR` instruction, the
     *  subroutine will be executed in a single chunk.
     *
     *  @note If the current instruction is a branch instruction which never
     *  returns, the emulator will remain in running state. Calling this
     *  function will then be equivalent to a calling run(), with the exception
     *  of a small runtime overhead since the emulator will check after the
     *  each instruction if the program counter has reached it's target
     *  location.
     */
    void stepOver();
    /// Asynchronous version of stepOver(): queues the request and returns at once.
    void stepOverAsync();

    void finishLine();
    /// Asynchronous version of finishLine(): queues the request and returns at once.
    void finishLineAsync();
    void finishFrame();
    /// Asynchronous version of finishFrame(): queues the request and returns at once.
    void finishFrameAsync();


    /// @}
    /// @name Synchronizing the emulator thread
    /// @{

    /** @brief  Sends a wakeup signal to the emulator thread.
     *
     *  To compute frames at the proper pace, the emulator core expects the GUI
     *  to send a wakeup signal on each VSYNC pulse. Once this signal is
     *  received, the emulator thread starts computing all missing frames. To
     *  minimize jitter, the wakeup signal should be sent right after the
     *  current texture has been handed over to the GPU.
     */
    void wakeUp();


    /// @}
    /// @name Configuring the emulator
    /// @{

    /** @brief  Launches the emulator thread.
     *
     *  This function must be called in the initialization procedure of the
     *  emulator. It launches the emulator thread and registers a callback
     *  function to the message queue. The callback function is a message
     *  receiver processing all incoming messages from the emulator.
     *
     *  @param  listener    An arbitrary pointer which will be passed to the
     *  registered callback function as first argument. You can use the argument
     *  to pass the address of an object into the callback function. Inside the
     *  callback you can utilize the pointer to invoke a message processing
     *  function on that object.
     *  @param  func        The callback function.
     */
    void launch(const void *listener, Callback *func);

    /** @brief  Unregisters the listener and its callback function.
     *
     *  Messages that arrive afterwards are kept in the message queue until a
     *  new listener is registered.
     */
    void removeListener();

    /** @brief  Returns true if the emulator has been launched.
     */
    bool isLaunched() const;

    /** @brief  Queries a configuration option.
     *
     *  This is the main function to query a configuration option.
     *
     *  @param option   The option to query
     *
     *  @note Some options require an additional parameter to uniquely
     *  determine the configured component. For those options, this function
     *  must not be called.
     */
    i64 get(Opt option) const;

    /** @brief  Queries a configuration option.
     *
     *  This is the main function to query a configuration option.
     *
     *  @param option   The option to query
     *  @param id       The component to query
     *
     *  @note This function must only be called for those options that require
     *  an additional parameter to uniquely determine the configured component.
     */
    i64 get(Opt option, isize id) const;

    /** @brief  Configures a component.
     *
     *  This is the main function to set an configuration option.
     *
     *  @param opt      The option to set
     *  @param value    The option's value
     *
     *  @note If this function is called for an options that applies to multiple
     *  components, all components are configured with the specified value.
     */
    void set(Opt opt, i64 value);
    /// Asynchronous version of set(): queues the request and returns at once.
    void setAsync(Opt opt, i64 value);

    /** @brief  Configures a component.
     *
     *  This is the main function to set an configuration option.
     *
     *  @param opt      The option to set
     *  @param id       The component to configure
     *  @param value    The option's value
     *
     *  @note This function must only be called for those options that require
     *  an additional parameter to uniquely determine the configured component.
     */
    void set(Opt opt, i64 value, isize id);
    /// Asynchronous version of set(): queues the request and returns at once.
    void setAsync(Opt opt, i64 value, isize id);

    /** @brief  Checks an option value without applying it.
     *
     *  @throw  Error if the value is invalid for the option.
     */
    void check(Opt opt, i64 value);
    void check(Opt opt, i64 value, isize id);

    /** @brief  Exports the current configuration.
     *
     *  The current configuration is exported in form of a RetroShell script.
     *  Reading in the script at a later point will restore the configuration.
     *
     *  @param diff     If true, only options that differ from their default
     *                  values are exported.
     */
    void exportConfig(const std::filesystem::path &path, bool diff = false) const;
    void exportConfig(std::ostream &stream, bool diff = false) const;


    /// @}
    /// @name Using the command queue
    /// @{

    /** @brief  Runs a function on the emulator thread and waits until it is done.
     *
     *  The function is executed between two frames, in the order of the
     *  requests that were queued before. An exception thrown by the function
     *  is passed on to the caller.
     *
     *  @throw  CoreError (CoreError::NOT_LAUNCHED) if the emulator thread cannot carry
     *          out the request (see put()).
     */
    void call(const std::function<void()> &fn);

    /** @brief  Queues a function for the emulator thread and returns at once.
     *
     *  @param  done    If given, called on the emulator thread once the
     *                  function has been carried out, with the exception the
     *                  function threw (or null).
     */
    void callAsync(std::function<void()> fn,
                   std::function<void(std::exception_ptr)> done = nullptr);

    /** @brief  Feeds a command into the command queue and waits until it has
     *          been carried out.
     *
     *  @throw  The exception thrown by the command, or CoreError
     *          (CoreError::NOT_LAUNCHED) if the emulator thread has not been
     *          launched, is halted, is suspended by the calling thread, or if
     *          the function is called from the emulator thread itself. Use
     *          putAsync() in these situations.
     */
    void put(const Command &cmd);
    void put(Cmd type, i64 payload = 0, i64 payload2 = 0) { put(Command(type, payload, payload2)); }
    void put(Cmd type, ConfigCmd payload)  { put(Command(type, payload)); }
    void put(Cmd type, SliderCmd payload)  { put(Command(type, payload)); }
    void put(Cmd type, KeyCmd payload)  { put(Command(type, payload)); }
    void put(Cmd type, CoordCmd payload)  { put(Command(type, payload)); }
    void put(Cmd type, GamePadCmd payload)  { put(Command(type, payload)); }
    void put(Cmd type, TapeCmd payload)  { put(Command(type, payload)); }

    /** @brief  Feeds a command into the command queue and returns at once.
     */
    void putAsync(const Command &cmd);
    void putAsync(Cmd type, i64 payload = 0, i64 payload2 = 0) { putAsync(Command(type, payload, payload2)); }
    void putAsync(Cmd type, ConfigCmd payload)  { putAsync(Command(type, payload)); }
    void putAsync(Cmd type, SliderCmd payload)  { putAsync(Command(type, payload)); }
    void putAsync(Cmd type, KeyCmd payload)  { putAsync(Command(type, payload)); }
    void putAsync(Cmd type, CoordCmd payload)  { putAsync(Command(type, payload)); }
    void putAsync(Cmd type, GamePadCmd payload)  { putAsync(Command(type, payload)); }
    void putAsync(Cmd type, TapeCmd payload)  { putAsync(Command(type, payload)); }
    /// @}


    /** @brief  Custom APIs of subcomponents
     */
    static DefaultsAPI defaults;
    AtariAPI atari;
    MemoryAPI mem;
    CPUAPI cpu;
    PIAAPI pia;
    TIAAPI tia;
    AudioPortAPI audioPort;
    VideoPortAPI videoPort;
    XRayAPI xray;
    LogicAnalyzerAPI logicAnalyzer;
    ControlPortAPI controlPort1, controlPort2;
    CartPortAPI cartPort;
    RemoteManagerAPI remoteManager;
    RetroShellAPI retroShell;


    /// @name Danger zone
    /// @{

    /** @brief  Gives access to the internal components
     *
     *  @warning These are advanced interfaces. They return the internal objects
     *  the APIs operate on, bypassing all synchronization the dedicated API
     *  functions provide. Use them only while the emulator is suspended. To
     *  make use of the objects, include the corresponding internal headers.
     *  What they offer is not covered by any compatibility promise.
     *
     *  The getters that take a number throw a CoreError (CoreError::OPT_INV_ARG)
     *  if the number is out of range.
     */
    class Emulator &getEmulator();
    class Atari &getAtari();
    class Memory &getMemory();
    class CPU &getCPU();
    class PIA &getPIA();
    class TIA &getTIA();
    class AudioPort &getAudioPort();
    class VideoPort &getVideoPort();
    class XRay &getXRay();
    class LogicAnalyzer &getLogicAnalyzer();
    class ControlPort &getControlPort(isize nr);
    class Joystick &getJoystick(isize port);
    class Paddle &getPaddle(isize port);
    class CartPort &getCartPort();
    class RemoteManager &getRemoteManager();
    class RetroShell &getRetroShell();
    class Defaults &getDefaults();
    /// @}
};

}
