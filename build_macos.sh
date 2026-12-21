#!/bin/bash
# STOCH - one-step macOS build (personal use).
# Builds a universal (Apple Silicon + Intel) VST3 + AU + Standalone, installs the plug-ins
# into ~/Library/Audio/Plug-Ins and validates the AU with auval.
# Requirements: Xcode (from the App Store, opened once), CMake 3.22+ (brew install cmake), git.
set -e
cd "$(dirname "$0")"

command -v cmake >/dev/null || { echo "CMake missing: brew install cmake"; exit 1; }
xcode-select -p >/dev/null 2>&1 || { echo "Xcode command line tools missing: xcode-select --install"; exit 1; }

JOBS=$(sysctl -n hw.ncpu)
# Optional: ./build_macos.sh native   -> optimise only for THIS Mac's CPU architecture (faster, not universal)
EXTRA=""
if [ "$1" = "native" ]; then EXTRA="-DSTOCH_UNIVERSAL_MACOS=OFF -DCMAKE_OSX_ARCHITECTURES=$(uname -m)"; fi

cmake -B build-macos -G Xcode -DCMAKE_BUILD_TYPE=Release $EXTRA      # downloads JUCE 8.0.4 on first run
cmake --build build-macos --config Release --target stoch_core_tests -- -quiet
./build-macos/Release/stoch_core_tests | tail -1
cmake --build build-macos --config Release --target STOCH_All -- -quiet -jobs "$JOBS"

echo
echo "Installed (COPY_PLUGIN_AFTER_BUILD):"
ls -d ~/Library/Audio/Plug-Ins/VST3/STOCH.vst3 ~/Library/Audio/Plug-Ins/Components/STOCH.component 2>/dev/null || true
echo "Standalone app: build-macos/STOCH_artefacts/Release/Standalone/STOCH.app"
echo
echo "Validating the Audio Unit (auval)..."
killall -9 AudioComponentRegistrar 2>/dev/null || true   # refresh the AU cache
auval -v aumu Stc1 Stch | tail -3
