# Changelog

## Unreleased

- Proposed rebuilding Terracotta on the Dinghy platform instead of stripping Felucca further. See [Platform migration](specs/platform-migration.md).
- Fixed the browser emulator, which no longer loaded after the ANALOG-only change: the host simulation's error message pulled stdio into the WebAssembly build.
- The `TERRA` palette dresses the Terracotta HOME as a red-figure vase panel, with tongues, ladder bands and a meander around the two oscillators and 2 px waveforms. Other palettes show plain oscillator cards without the border. The specs now describe the style as red-figure, as the palette always was. See [Visual language](specs/terracotta-fm1-ui.md#visual-language).
- Removed every engine except `ANALOG`: DIGITAL, PHASE, LOFI, SAMPLE, VOICE, TRIO, WHEEL, GRAIN, PHYS, DRUM, NOISE, FM6 and SLICE, with the bundled samples, the FM6 patch bank and the drum grid. All four parts start on ANALOG sounds; part 4 plays its beat as notes. The firmware package is about half its former size. See [Scope](SPEC.md#scope).
- Removed the web editor. The device keeps only `INFO` and the full backup in its [USB protocol](web/DEVICE_PROTOCOL.md); the other SysEx commands, live sync and the editor's settings, MIDI learn and CUSTOM palette commands are gone.
- Added **Restore from a backup** to the installer page. Backups are now `terracotta-backup` files with eight objects; Felucca archives are refused.
- Added stage-wide HOLD on PLAY/STOP and KILL on ARP. Hold SAVE for the original transport and arpeggiator actions.
- Documented the next development milestones and the current verification state in [the roadmap](SPEC.md#development-roadmap).
- Added the Terracotta voice with two independently voiced oscillators, separate octave registers, a driven mixer, and two-note legato paraphony through a shared filter and amplifier.
- Made `TERRACOTTA` the fresh-start sound. HOME shows both oscillators and gives direct access to cutoff, resonance, mix, and detune. Added matching colors to the browser emulator.
- Added Terracotta branding and delay throw instructions to the browser emulator.
- Added momentary DELAY THROW on REC with LED feedback, and moved the original recording gestures to SAVE + REC.
- Implemented one-press HOME, fresh-install SELECT page navigation, and the `TERRA` palette with a Terracotta startup screen.
- Added the [English project README](README.md) with the instrument overview and source build instructions.
- Specified a [performance-first stage workflow](specs/terracotta-fm1-ui.md#live-performance) with direct cutoff and resonance controls on HOME.
- Defined the [Erebus-inspired synthesis target](specs/terracotta-synthesis.md), including two-note paraphony, a shared resonant filter, and lo-fi echo.
- Started the [Terracotta fork](https://github.com/starmojo/Terracotta) from [Felucca v1.8.4](https://github.com/hugelton/Felucca/releases/tag/v1.8.4).
- Established the [Terracotta stage UI baseline](specs/terracotta-fm1-ui.md) for the M-VAVE FM-1, including both oscillator footage controls and dedicated stage buttons.

