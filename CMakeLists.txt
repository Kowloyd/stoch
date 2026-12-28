# STOCH — Hybrid Stochastic Spectral Synthesizer
# Universal CMake build: VST3 / AU / Standalone on Windows, macOS (Intel + Apple Silicon) and Linux.
#
# NOTE: per the project rules, platform release builds are only started after explicit approval.
#       Configure-only and the framework-free core tests can be run at any time.

cmake_minimum_required (VERSION 3.22)

# macOS: must be set BEFORE project() to affect every target (universal arm64 + x86_64, macOS 10.13+)
option (STOCH_UNIVERSAL_MACOS   "Build a universal (arm64 + x86_64) macOS binary" ON)
if (CMAKE_HOST_SYSTEM_NAME STREQUAL "Darwin")
    if (STOCH_UNIVERSAL_MACOS AND NOT CMAKE_OSX_ARCHITECTURES)
        set (CMAKE_OSX_ARCHITECTURES "arm64;x86_64" CACHE STRING "" FORCE)
    endif()
    if (NOT CMAKE_OSX_DEPLOYMENT_TARGET)
        set (CMAKE_OSX_DEPLOYMENT_TARGET "10.13" CACHE STRING "" FORCE)
    endif()
endif()

project (STOCH VERSION 0.1.0 LANGUAGES C CXX)

set (CMAKE_CXX_STANDARD 20)
set (CMAKE_CXX_STANDARD_REQUIRED ON)
set (CMAKE_CXX_EXTENSIONS OFF)

option (STOCH_BUILD_PLUGIN      "Build the JUCE plugin targets (VST3/AU/Standalone)" ON)
option (STOCH_BUILD_TESTS       "Build framework-free DSP tests" ON)
option (STOCH_BUILD_HOST_TEST   "VST3 host test: loads the built STOCH.vst3 like a DAW (tests/VST3HostTest.cpp)" OFF)
option (STOCH_BUILD_GUI_SNAPSHOT "Headless GUI snapshot tool (renders every page to PNG for review)" OFF)
set    (STOCH_JUCE_DIR "" CACHE PATH "Path to an existing JUCE 8 checkout (otherwise fetched)")
option (STOCH_NATIVE_ARCH       "Optimise for THIS computer's CPU (-march=native). Personal builds only" OFF)

option (STOCH_INSTALL_AFTER_BUILD "Copy VST3/AU into the user plug-in folders after building (personal use)" ON)

# ----------------------------------------------------------------------------- core DSP (no JUCE)
add_library (stoch_core STATIC
    Source/core/Params.cpp
    Source/core/NoiseEngines.cpp
    Source/core/Wavetables.cpp
    Source/core/ClassicSynth.cpp
    Source/core/Spectral.cpp
    Source/core/Effects.cpp
    Source/core/StochEngine.cpp)
target_include_directories (stoch_core PUBLIC Source/core)
set_target_properties (stoch_core PROPERTIES POSITION_INDEPENDENT_CODE ON)
# SIMD: the DSP inner loops are written for auto-vectorisation (SoA, branch-free).
# x86-64: SSE4.2 baseline (x86-64-v2, every CPU since ~2009); ARM64: NEON is always on.
set (STOCH_SIMD_FLAGS "")
if (NOT MSVC AND CMAKE_SYSTEM_PROCESSOR MATCHES "x86_64|AMD64" AND NOT APPLE)
    if (STOCH_NATIVE_ARCH)
        set (STOCH_SIMD_FLAGS -march=native)
    else()
        set (STOCH_SIMD_FLAGS -march=x86-64-v2)
    endif()
elseif (MSVC AND STOCH_NATIVE_ARCH)
    set (STOCH_SIMD_FLAGS /arch:AVX2)
endif()

if (MSVC)
    target_compile_options (stoch_core PRIVATE /W4 /fp:fast /O2 ${STOCH_SIMD_FLAGS})
else()
    target_compile_options (stoch_core PRIVATE -O3 -Wall -Wextra -Wno-unused-parameter -ffast-math -fno-finite-math-only ${STOCH_SIMD_FLAGS})
endif()

if (STOCH_BUILD_TESTS)
    enable_testing()
    add_executable (stoch_core_tests tests/CoreTests.cpp Source/plugin/FactoryPresets.cpp)
    target_include_directories (stoch_core_tests PRIVATE Source)
    target_link_libraries (stoch_core_tests PRIVATE stoch_core)
    add_test (NAME stoch_core_tests COMMAND stoch_core_tests)
endif()

# ----------------------------------------------------------------------------- JUCE
if (STOCH_BUILD_PLUGIN OR STOCH_BUILD_GUI_SNAPSHOT OR STOCH_BUILD_HOST_TEST)
    if (STOCH_JUCE_DIR)
        add_subdirectory (${STOCH_JUCE_DIR} JUCE)
    else()
        include (FetchContent)
        FetchContent_Declare (JUCE GIT_REPOSITORY https://github.com/juce-framework/JUCE.git GIT_TAG 8.0.4 GIT_SHALLOW TRUE)
        FetchContent_MakeAvailable (JUCE)
    endif()
    juce_add_binary_data (StochAssets SOURCES Resources/logo.png)
endif()

set (STOCH_UI_SOURCES
    Source/plugin/PluginProcessor.cpp
    Source/plugin/PresetManager.cpp
    Source/plugin/FactoryPresets.cpp
    Source/gui/StochLookAndFeel.cpp
    Source/gui/Widgets.cpp
    Source/gui/Pages.cpp
    Source/gui/PresetBrowser.cpp
    Source/gui/PluginEditor.cpp)

# ----------------------------------------------------------------------------- JUCE plugin
if (STOCH_BUILD_PLUGIN)

    set (STOCH_FORMATS VST3 Standalone)
    if (APPLE)
        list (APPEND STOCH_FORMATS AU)
    endif()

    juce_add_plugin (STOCH
        PRODUCT_NAME                "STOCH"
        COMPANY_NAME                "STOCH Instruments"        # personal build
        BUNDLE_ID                   "com.stochinstruments.stoch"
        PLUGIN_MANUFACTURER_CODE    Stch                        # 4 chars, at least one upper-case (AU rule)
        PLUGIN_CODE                 Stc1
        FORMATS                     ${STOCH_FORMATS}
        IS_SYNTH                    TRUE
        NEEDS_MIDI_INPUT            TRUE
        NEEDS_MIDI_OUTPUT           TRUE
        IS_MIDI_EFFECT              FALSE
        EDITOR_WANTS_KEYBOARD_FOCUS FALSE
        COPY_PLUGIN_AFTER_BUILD     ${STOCH_INSTALL_AFTER_BUILD}
        VST3_CATEGORIES             Instrument Synth
        AU_MAIN_TYPE                kAudioUnitType_MusicDevice
        MICROPHONE_PERMISSION_ENABLED FALSE)

    target_sources (STOCH PRIVATE ${STOCH_UI_SOURCES})
    target_include_directories (STOCH PRIVATE Source Source/core)

    target_compile_definitions (STOCH PUBLIC
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0
        JUCE_VST3_CAN_REPLACE_VST2=0
        JUCE_DISPLAY_SPLASH_SCREEN=0
        JUCE_REPORT_APP_USAGE=0
        DONT_SET_USING_JUCE_NAMESPACE=1)

    target_link_libraries (STOCH
        PRIVATE
            stoch_core
            StochAssets
            juce::juce_audio_utils
        PUBLIC
            juce::juce_recommended_config_flags
            juce::juce_recommended_lto_flags
            juce::juce_recommended_warning_flags)
endif()

# ----------------------------------------------------------------------------- GUI snapshot (review / CI)
if (STOCH_BUILD_GUI_SNAPSHOT)
    juce_add_console_app (StochGuiSnapshot PRODUCT_NAME "StochGuiSnapshot")
    target_sources (StochGuiSnapshot PRIVATE tests/GuiSnapshot.cpp ${STOCH_UI_SOURCES})
    target_include_directories (StochGuiSnapshot PRIVATE Source Source/core)
    target_compile_definitions (StochGuiSnapshot PRIVATE
        JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0 DONT_SET_USING_JUCE_NAMESPACE=1 JUCE_MODAL_LOOPS_PERMITTED=1
        JUCE_USE_XRANDR=0 JUCE_USE_XINERAMA=0 JUCE_USE_XCURSOR=0 JUCE_USE_XRENDER=0 JUCE_USE_XSHM=0)
    target_link_libraries (StochGuiSnapshot PRIVATE stoch_core StochAssets
        juce::juce_audio_processors juce::juce_gui_basics juce::juce_recommended_config_flags)
endif()

# ----------------------------------------------------------------------------- VST3 host test (CI)
if (STOCH_BUILD_HOST_TEST)
    juce_add_console_app (StochVST3HostTest PRODUCT_NAME "StochVST3HostTest")
    target_sources (StochVST3HostTest PRIVATE tests/VST3HostTest.cpp)
    target_compile_definitions (StochVST3HostTest PRIVATE JUCE_PLUGINHOST_VST3=1 JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0 JUCE_MODAL_LOOPS_PERMITTED=1)
    target_link_libraries (StochVST3HostTest PRIVATE juce::juce_audio_processors juce::juce_recommended_config_flags)
endif()
