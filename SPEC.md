# Terracotta specifications

Terracotta is a live-performance synthesizer for the M-VAVE FM-1. It pairs an Erebus-inspired virtual-analog voice with immediate physical control over the sound while playing.

Terracotta is a fork of Felucca, the open-source firmware for the M-VAVE FM-1. Its initial `main` commit is `a099e112dafc1654127ad5c9e560257dd0d31159`, the commit tagged `v1.8.4` upstream. Active upstream development has ended. [Terracotta fork](https://github.com/starmojo/Terracotta) · [Felucca upstream](https://github.com/hugelton/Felucca) · [Felucca v1.8.4](https://github.com/hugelton/Felucca/releases/tag/v1.8.4)

Felucca's source build uses Git submodules for the sound engines and the FM-1 hardware layer. The firmware is GPL-3.0-only, with separate licenses for those components. [Baseline build instructions](https://github.com/hugelton/Felucca/blob/v1.8.4/BUILDING.md) · [Baseline licensing](https://github.com/hugelton/Felucca/blob/v1.8.4/LICENSING.md)

## Specifications

- [Terracotta synthesis](specs/terracotta-synthesis.md) — sound reference, signal path, and note behavior.
- [Terracotta stage UI on the M-VAVE FM-1](specs/terracotta-fm1-ui.md) — front-panel layout, performance controls, and hardware validation.
- [Platform migration](specs/platform-migration.md) — proposed move from Felucca to the Dinghy platform: reasons, what moves, phases.
- [Device protocol](web/DEVICE_PROTOCOL.md) — the USB SysEx commands that the installer uses for a full backup and restore.

## Scope

Terracotta is one instrument, not a groovebox. Its firmware keeps only what serves the two-oscillator voice and playing it live. Removing the rest frees flash and CPU and keeps the panel focused.

- **Kept:** the `ANALOG` engine with the Terracotta mode, the arpeggiator, transport, piano roll, step and live recording, count-in, four parts with the mixer, user presets, chords and scales, palettes, USB audio, MIDI learn, the second core, and the updater with its full backup and restore.
- **Removed:** Felucca's other engines (DIGITAL, PHASE, LOFI, SAMPLE, VOICE, TRIO, WHEEL, GRAIN, PHYS, DRUM, NOISE, FM6, SLICE) with their sample, FM6 and drum-grid data, and the web editor. Sounds, sequences and settings are edited on the device. The installer page saves and restores complete backups.
- **No compatibility:** Felucca's presets, projects and backup archives do not load. The firmware ignores Felucca data that it finds in flash and does not erase it; the next save overwrites it.

## Development roadmap

The current preview has a playable two-oscillator preset with independent registers and waveforms, two-note paraphony, a dedicated HOME screen, and the HOLD, DELAY THROW, and KILL performance gestures. The firmware package builds, the emulator passes its audio and panel tests, and the reference audio renders match. Physical FM-1 testing remains open. See the [README](README.md) for build and emulator commands.

1. **Stage controls.** KILL clears held notes and MIDI note state. HOLD sustains live notes across pages. SAVE provides access to the original transport and arpeggiator actions. Check the gestures and the PLAY and REC indicators on the physical panel during FM-1 validation.
2. **Oscillator performance.** Implement hard SYNC from OSC1 to OSC2, its SEQ indicator, and independent glide times. Exercise each gesture while two keys are held and either key is released. Confirm that pitch and gates stay consistent when changing pages or toggling sync during a phrase.
3. **Sound and quick pages.** Tune the resonant filter, envelope response, and lo-fi echo against level-matched Erebus reference phrases. Bring the most useful filter, modulation, and space controls to ENV, LFO, and FX, with SELECT for secondary parameters. Check that the player can shape a bass, a sync lead, and an echo phrase without interrupting the notes.
4. **FM-1 preview.** Validate TFT readability, encoder response, button reach, LEDs, simultaneous gestures, USB/TRS MIDI, and audio load on a physical unit. Check that Terracotta's own presets and projects save and load, that a backup restores, and exercise the recovery path before packaging a preview for distribution.

Use the browser emulator for each milestone and check the resulting musical gesture as well as the control state. The next implementation task is oscillator hard sync, followed by independent glide.

