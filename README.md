# NULL//FILL

**An autonomous vocal mutation laboratory that only speaks in the gaps.**

Created by **Leonel Feijoó**.

NULL//FILL is an experimental audio effect built as a VST3 with JUCE. It continuously captures a short rolling memory of the incoming voice, detects confirmed pauses, then mutates fragments of that voice into new material. The generated layer is hard-gated outside confirmed gaps: when the voice returns, the generated layer is muted immediately. The dry voice remains present.

No external samples, cloud services, or AI models are used. The source voice is the only raw material.

## The ten mutation fields

The mode selector combines ten distinct transformations in one engine:

1. **ORGANISM** — breathing, moving formant-like bands.
2. **PHANTOM MEMORY** — spectral afterimages and unstable residue.
3. **VOCAL FOSSIL** — brittle, quantized mineral partials.
4. **ANATOMY.EXE** — moving throat / nasal-style resonances.
5. **SPECIES** — unstable harmonic populations and pitch mutations.
6. **MATTER** — elastic, liquid-metal nonlinear behaviour.
7. **NULL** — subtractive phase voids and pulsing absences.
8. **PARASITE** — a secondary oscillator coupled to the source fragment.
9. **DREAM ENGINE** — drifting, unstable pitch-cloud behaviour.
10. **XENOLINGUA** — fragmented formant structures and alien articulation.

## Controls

- **Threshold** — voice detection threshold in dBFS.
- **Gap Hold** — minimum quiet time before synthesis begins.
- **Grain** — source-fragment duration.
- **Density** — grain events per second.
- **Mutation** — random pitch, timing, and behaviour deviation.
- **Pitch** — global transposition of source fragments.
- **Matter** — nonlinear / physical-model character.
- **Spectral** — resonant and harmonic complexity.
- **Space** — stereo behaviour.
- **Wet** — generated layer level.
- **Output** — final output gain.
- **Auto Evolve** — continuously varies event spacing and source mutation.
- **Mutate** — randomizes the current mutation field and its core parameters.

## Build locally

Requirements:
- CMake 3.22 or newer.
- A C++17 compiler (Visual Studio 2022 on Windows, Xcode on macOS, GCC/Clang on Linux).
- Internet access on the first configure; CMake downloads JUCE 8.0.6 through FetchContent.
- On Linux, install JUCE's normal audio / X11 / OpenGL development dependencies. The GitHub workflow lists the Ubuntu packages.

### Windows (PowerShell / Developer Command Prompt)

```powershell
cmake -S . -B build -A x64
cmake --build build --config Release --target NULLFILL_VST3 --parallel
```

### macOS / Linux

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release --target NULLFILL_VST3 --parallel
```

The VST3 bundle is generated at:

```text
build/NULLFILL_artefacts/Release/VST3/NULLFILL.vst3
```

Copy the `.vst3` bundle to your system's VST3 plug-in directory, then rescan plug-ins in FL Studio.

## Build on GitHub

1. Create a new GitHub repository.
2. Upload / push the contents of this folder to the repository's `main` branch.
3. Open **Actions** and run **Build NULL//FILL VST3**, or push a commit.
4. The workflow builds Windows, macOS and Linux VST3 bundles.
5. Download the matching bundle from the workflow run's **Artifacts** section.

The workflow is in `.github/workflows/build-vst3.yml` and uses JUCE 8.0.6 via CMake FetchContent.

## Important prototype notes

- This is an experimental first integrated build, not a commercially validated release.
- The gap detector uses an envelope threshold and a configurable hold time. Extremely quiet vocal tails may be interpreted as silence; adjust Threshold and Gap Hold to taste.
- The engine uses a rolling five-second source memory and granular resynthesis with ten algorithmic mutation fields. The mode names describe sonic design goals, not machine-learning models or physically exact acoustic simulations.
- The generated layer is gated off as soon as the detector identifies the return of the voice. A short fade-in is used when a gap is confirmed to avoid clicks.
- Test with moderate Wet and Output levels first. Some combinations can produce high peaks.
- JUCE is fetched from its upstream repository. Review JUCE's current licensing terms before distributing a commercial build.

## Project structure

```text
NULLFILL/
├── .github/workflows/build-vst3.yml
├── Source/
│   ├── PluginProcessor.h
│   ├── PluginProcessor.cpp
│   ├── PluginEditor.h
│   └── PluginEditor.cpp
├── CMakeLists.txt
└── README.md
```

---

**NULL//FILL — The voice between words.**
