# STOCH — Build Instructions

> **Rule:** release builds for Windows / macOS are started only after explicit approval
> of the target platform. The commands below are documentation and were not run for any
> plugin format in this phase.

## Requirements

| | Windows 10/11 x64 | macOS (Intel + Apple Silicon) | Linux x64 |
|---|---|---|---|
| Compiler | Visual Studio 2022 (MSVC 19.3x) | Xcode 15+ (Apple Clang) | GCC 11+ or Clang 14+ |
| CMake | 3.22+ | 3.22+ | 3.22+ |
| JUCE | 8.0.4 (fetched automatically, or `-DSTOCH_JUCE_DIR=/path/to/JUCE`) | same | same |
| Extra | — | — | `libasound2-dev libjack-jackd2-dev libfreetype6-dev libx11-dev libxcomposite-dev libxcursor-dev libxext-dev libxinerama-dev libxrandr-dev libxrender-dev libgl1-mesa-dev` |

JUCE is free to use under AGPLv3, or under a commercial / Starter licence. Choosing the
licence is an open decision (see DEVELOPMENT_LOG.md).

## Core DSP only (any platform, no JUCE)

```bash
cmake -B build -DSTOCH_BUILD_PLUGIN=OFF -DCMAKE_BUILD_TYPE=Release
cmake --build build --target stoch_core_tests
ctest --test-dir build --output-on-failure
./build/stoch_core_tests --demo        # renders stoch_demo.wav
./build/stoch_core_tests --params-md   # regenerates PARAMETER_REFERENCE.md
```

## macOS: one-step build (personal use)

1. Install **Xcode** from the App Store, open it once and accept the licence.
2. Install **CMake**: `brew install cmake` (or the CMake.app from cmake.org).
3. In the STOCH folder run:
   ```bash
   ./build_macos.sh          # universal: Apple Silicon + Intel
   ./build_macos.sh native   # only this Mac's architecture: faster build
   ```
The script downloads JUCE 8.0.4 (needs internet on the first run), runs the DSP tests and
builds VST3 + AU + Standalone. It copies the plug-ins into `~/Library/Audio/Plug-Ins/VST3`
and `~/Library/Audio/Plug-Ins/Components`, then validates the AU with `auval`.
A plug-in you build yourself needs no signing: Xcode ad-hoc signs it automatically, and
Gatekeeper does not block locally built files. Presets live in `~/Library/STOCH/Presets`.

## Plugin (manual commands)

```bash
# macOS universal (arm64 + x86_64): VST3 + AU + Standalone
cmake -B build -G Xcode -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release --target STOCH_All

# Windows x64: VST3 + Standalone
cmake -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Release --target STOCH_All

# Linux x64: VST3 + Standalone
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --target STOCH_All -j
```

Artefacts are written to `build/STOCH_artefacts/<Config>/{VST3,AU,Standalone}`.
`COPY_PLUGIN_AFTER_BUILD` is off, so nothing is installed into system folders automatically.

## GUI snapshot tool (review / CI)

Renders every page to PNG without a host or an audio device:

```bash
cmake -B build-snap -DSTOCH_BUILD_PLUGIN=OFF -DSTOCH_BUILD_GUI_SNAPSHOT=ON
cmake --build build-snap --target StochGuiSnapshot
./build-snap/StochGuiSnapshot_artefacts/Release/StochGuiSnapshot shots 0   # 0 = factory preset index
```

On minimal Linux images without the X extension headers, configure with
`CXXFLAGS="-DJUCE_USE_XRANDR=0 -DJUCE_USE_XINERAMA=0 -DJUCE_USE_XCURSOR=0 -DJUCE_USE_XRENDER=0 -DJUCE_USE_XSHM=0"`.

## Before the first release build (still open)

1. Final company name, bundle ID and the 4-character manufacturer / plugin codes (`CMakeLists.txt`, marked `TODO(approval)`).
2. JUCE licence choice.
3. Code signing and notarisation (macOS) and Authenticode (Windows): certificates are needed.
4. Run `pluginval` (strictness 10) and the Steinberg VST3 validator on every platform build.
