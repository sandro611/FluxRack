# FluxRack — x64 VST3 multi-effects

FluxRack is an original JUCE-based serial multi-effects processor for Windows. It combines seven switchable modules in one stereo plugin: grain pitch, phaser, Runciter-style drive/ring modulation, delay, reverb, flanger, chorus-style modulation, and a separate stereo ping-pong echo. Delay and Echo include host-tempo sync with 1/4, 1/8, 1/16, and 2/4 note divisions. Each module has its own on/off switch, wet mix, and two effect-specific controls. Global controls provide shared pitch, grain, modulation, time, feedback, and tone adjustment, plus master output mix. The Randomize All button assigns fresh values to every automatable parameter and reports the changes to the host.

## Build on Windows

Requirements: Visual Studio 2022 with the **Desktop development with C++** workload, CMake 3.22+, Git, and an internet connection for the first configure (JUCE 8.0.6 is fetched by CMake).

Open a Developer PowerShell in this folder and run:

```powershell
cmake -S . -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Release --target FluxRack_VST3
```

The plugin bundle is produced under `build/FluxRack_artefacts/Release/VST3/FluxRack.vst3`. Install that bundle into `%CommonProgramFiles%\VST3` (or configure your DAW to scan its current build location), then rescan plugins. A Standalone target is also available.

To open the generated solution, use `build/FluxRack.sln`.

## Notes

- This folder contains the complete source project; no prebuilt binary is included.
- The sound and UI are original and use generic effect concepts. “Runciter” is used here as an internal module name for a drive plus ring-mod effect.
- The grain shifter is a lightweight overlapping-grain pitch effect. Delay, echo, and reverb use compact original algorithms designed for this creative multi-effects processor.
- Save/load and host automation are supported through JUCE's parameter state.
