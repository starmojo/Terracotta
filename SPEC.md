# Terracotta specifications

Terracotta is a live-performance synthesizer for the M-VAVE FM-1. It pairs an Erebus-inspired virtual-analog voice with immediate physical control over the sound while playing.

Terracotta is a fork of Felucca, the open-source firmware for the M-VAVE FM-1. Its initial `main` commit is `a099e112dafc1654127ad5c9e560257dd0d31159`, the commit tagged `v1.8.4` upstream. Active upstream development has ended. [Terracotta fork](https://github.com/starmojo/Terracotta) · [Felucca upstream](https://github.com/hugelton/Felucca) · [Felucca v1.8.4](https://github.com/hugelton/Felucca/releases/tag/v1.8.4)

Felucca's source build uses Git submodules for the sound engines and the FM-1 hardware layer. The firmware is GPL-3.0-only, with separate licenses for those components. [Baseline build instructions](https://github.com/hugelton/Felucca/blob/v1.8.4/BUILDING.md) · [Baseline licensing](https://github.com/hugelton/Felucca/blob/v1.8.4/LICENSING.md)

## Specifications

- [Terracotta synthesis](specs/terracotta-synthesis.md) — sound reference, signal path, and note behavior.
- [Terracotta stage UI on the M-VAVE FM-1](specs/terracotta-fm1-ui.md) — front-panel layout, performance controls, and hardware validation.

## Development roadmap

The current preview has a playable two-oscillator preset with independent registers and waveforms, two-note paraphony, a dedicated HOME screen, and the HOLD, DELAY THROW, and KILL performance gestures. The firmware package builds, the emulator passes its audio and panel tests, and all 99 reference audio renders match. Physical FM-1 testing remains open. See the [README](README.md) for build and emulator commands.

1. **Stage controls.** KILL clears held notes and MIDI note state. HOLD sustains live notes across pages. SAVE provides access to the original transport and arpeggiator actions. Check the gestures and the PLAY and REC indicators on the physical panel during FM-1 validation.
2. **Oscillator performance.** Implement hard SYNC from OSC1 to OSC2, its SEQ indicator, and independent glide times. Exercise each gesture while two keys are held and either key is released. Confirm that pitch and gates stay consistent when changing pages or toggling sync during a phrase.
3. **Sound and quick pages.** Tune the resonant filter, envelope response, and lo-fi echo against level-matched Erebus reference phrases. Bring the most useful filter, modulation, and space controls to ENV, LFO, and FX, with SELECT for secondary parameters. Check that the player can shape a bass, a sync lead, and an echo phrase without interrupting the notes.
4. **FM-1 preview.** Validate TFT readability, encoder response, button reach, LEDs, simultaneous gestures, USB/TRS MIDI, and audio load on a physical unit. Check that existing presets and projects load, and exercise the recovery path before packaging a preview for distribution.

Use the browser emulator for each milestone and check the resulting musical gesture as well as the control state. The next implementation task is oscillator hard sync, followed by independent glide.

