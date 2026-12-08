# Terracotta

Terracotta is a firmware project for turning the M-VAVE FM-1 into a live-performance synthesizer. The two-oscillator Dreadbox Erebus Reissue inspires the sound and playing response. Greek black-figure pottery inspires the display.

## The instrument

The Terracotta voice starts with a saw at 8′ and a square at 16′. Each oscillator has its own waveform and register. Both pass through a driven mixer, a shared resonant low-pass filter, and one amplifier. Play a single key to hear both oscillators on the same note, or hold two keys to give the lower note to OSC1 and the higher note to OSC2.

Terracotta opens on HOME with both oscillators, their waveforms, and their current registers visible. K1 controls cutoff, K2 resonance, K3 oscillator mix, and K4 OSC2 detune. Turn PRESETS for OSC1's register and ALGORITHM for OSC2's. The first EDIT page has waveform controls on K1 and K4. To browse sounds, tap SAVE twice to open PRESETS, then turn the PRESETS encoder. The factory `TERRACOTTA` sound is in the ANALOG bank.

Press **PLAY/STOP** to toggle **HOLD**. With the green PLAY indicator lit, released notes from the keybed or MIDI keep sounding and new notes join them. Toggle HOLD off to release those notes while continuing to play the keys still down. Press **ARP** for **KILL** to silence all voices, turn HOLD off, and stop the transport.

Hold **REC** for **DELAY THROW**. Release it to restore the normal delay send and let the repeats decay. Press HOME to return to the filter controls in one step.

## Development status

Oscillator SYNC and separate glide times are planned. The current firmware uses Felucca's effects and the `TERRA` palette. [Felucca baseline release](https://github.com/hugelton/Felucca/releases/tag/v1.8.4)

Turn SELECT in PAGE mode to reach MIXER and CLOCK from HOME. An existing installation keeps its saved SELECT mode and palette. To try the defaults, choose **HOME (hold) → CONTROL → SELECT → PAGE** and **DISPLAY → COLOR → TERRA**.

Hold **SAVE** first and tap **PLAY/STOP** for the sequencer transport, **ARP** for the arpeggiator pages, or **REC** to arm or disarm recording. Press the second button before SAVE's long-press action. Keep REC held to open the recording tools. **GLO + PLAY/STOP** restarts playback with the internal clock, and **SEQ + REC** switches step or live entry on the piano roll.

## Build from source

Clone from an x86-64 Linux shell, such as Ubuntu in WSL on Windows. The source build uses the JieLi pi32v2 toolchain, the AC79 SDK, and Python 3 with Pillow and fontTools. The build guide explains setup and the `JIELI_TOOLCHAIN` and `AC79_SDK` paths. [Baseline build guide](https://github.com/hugelton/Felucca/blob/v1.8.4/BUILDING.md)

```sh
git clone --recurse-submodules https://github.com/starmojo/Terracotta.git
cd Terracotta
./build.sh
tests/run_tests.sh
```

The baseline build writes its firmware package to `build/felucca.fwsc`.

## Browser emulator

With Emscripten active, run these commands after the source build.

```sh
web/emu/build.sh
python3 -m http.server 8790 --bind 127.0.0.1 --directory build/emu
```

Open the [local emulator](http://127.0.0.1:8790/), click **Switch on**, and play the on-screen keys or the computer keyboard. Press **-** for HOLD, **9** for KILL, and hold **=** for DELAY THROW. Hold **8** as SAVE for the original button actions. Drag the knobs vertically or scroll over them. Presets and settings are stored in the browser.

## Documentation and license

- [Project specifications](SPEC.md)
- [Synthesis and playing behavior](specs/terracotta-synthesis.md)
- [FM-1 control layout](specs/terracotta-fm1-ui.md)
- [Changelog](CHANGELOG.md)

Terracotta is based on Felucca by Hügelton Instruments. The firmware is GPL-3.0-only. The submodules and bundled assets retain their respective licenses. [Felucca licensing and component credits](https://github.com/hugelton/Felucca/blob/v1.8.4/LICENSING.md)
