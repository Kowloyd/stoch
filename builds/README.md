# STOCH builds

Packaged by the manual GitHub Actions workflow (`.github/workflows/build.yml`, input
`commit_build`). Each zip is produced only after the DSP tests (500 presets) and the VST3 host
test have passed on that platform.

## Windows x64 — `windows-x64/STOCH-0.1.0-windows-x64.zip`

Built with Visual Studio 2022 (MSVC) on `windows-2022`. Not code-signed: it is a personal build.

1. Unzip.
2. Copy the folder **`VST3/STOCH.vst3`** to `C:\Program Files\Common Files\VST3\`.
3. Rescan plug-ins in your DAW (Cubase, Ableton Live, Reaper, FL Studio, Studio One, Bitwig…).
4. **`Standalone/STOCH.exe`** runs without a DAW (pick the audio / MIDI device in its Options).

The first time you run STOCH.exe, Windows SmartScreen may warn about an unknown publisher
(the build is unsigned): choose *More info → Run anyway*.
User presets are stored in `%APPDATA%\STOCH\Presets`.
