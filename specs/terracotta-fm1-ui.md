# Terracotta stage UI on the M-VAVE FM-1

**Status** · Design baseline pending hardware validation.

## Live performance

Terracotta starts on HOME, ready to play. K1 controls cutoff and K2 controls resonance. PRESETS and ALGORITHM set the two oscillator registers independently while playing the [Erebus-inspired voice](terracotta-synthesis.md).

HOLD, DELAY THROW, SYNC, and KILL work from any mode without changing pages. ENV, LFO, FX, and EDIT each open their primary page with one press. SELECT provides access to secondary controls. Pressing HOME returns directly to the performance view. Page and mode changes preserve the current sound and let held notes continue.

The current firmware shows each oscillator's waveform and register on HOME, with cutoff, resonance, mix, and detune on K1–K4. The two register encoders work on HOME, ENV, LFO, FX, and EDIT while the Terracotta voice is selected. SAVE > PRESETS is the sound browser. A fresh setup starts with the `TERRA` palette and SELECT in PAGE mode, which cycles HOME, MIXER, and CLOCK. Existing SELECT and palette settings are preserved. `TERRA` uses a near-black background, terracotta accents, and light text, after Greek red-figure pottery.

### Visual language

Red-figure vases leave the figures in the colour of the clay and paint the ground with black gloss; fine black lines draw the detail inside the figures. `TERRA` maps the gloss to the background, the clay to the theme colour, and the relief lines to the background colour drawn on theme-coloured fills. The ornaments come from the bands of a column krater and a hydria:

- **Tongues.** A rule with short hanging rays, from the krater neck. It crowns the HOME oscillator panels.
- **Ladder.** Two rules with a column of dots, from the krater's side bands. It frames each oscillator panel.
- **Meander.** A running key broken by saltire squares, from the hydria's ground band. It is the ground line under the oscillators.

The ornaments are drawn only with the `TERRA` palette, on the Terracotta HOME at normal size, where the oscillator panels sit on the black ground and the waveforms are 2 px wide. Other palettes and MENU > LARGE show plain oscillator cards. The ornaments are drawn as lines and rectangles, so they need no image assets.

## FM-1 hardware and factory reference

| Area | Physical layout |
| --- | --- |
| Left of display | MASTER potentiometer, SELECT, PRESETS, and ALGORITHM encoders, and OCT−/OCT+ buttons |
| Center | 1.54-inch color TFT. Terracotta uses physical controls for all input. |
| Right of display | K1–K4 above two rows of six function buttons |
| Upper function row, left to right | FX · SEL · ENV · LFO · EDIT · GLO |
| Lower function row, left to right | HOME · SAVE · ARP · SEQ · PLAY/STOP · REC |
| Bottom | 27 backlit silicone keys spanning approximately F3–G5 at the factory default octave and transpose |

There are seven continuous encoders and 14 buttons above the keybed, including OCT−/OCT+. PLAY/STOP is one button. SELECT is the left-hand encoder and SEL is the upper-row button. [FM-1 user manual, panel drawing](https://m.media-amazon.com/images/I/A1f3AttkBFL.pdf#page=1) · [FM-1 front-panel photo](https://danzaimusic.com/firmware/bangbang/readme/img/fm1-panel.webp)

| Control or group | Factory behavior documented in the manual |
| --- | --- |
| MASTER | Adjusts output level. |
| SELECT | Changes the page in the current mode. In FX it selects an effect slot. |
| PRESETS | Browses 128 presets. |
| ALGORITHM | Selects one of 32 FM algorithms. With OCT− or OCT+ held, adjusts transpose from −12 to +12 semitones. |
| OCT−/OCT+ | Shifts the keyboard by up to three octaves in either direction and indicates the offset with LEDs. Pressing both resets octave and transpose. |
| K1–K4 and TFT | The encoders edit the current parameters. The display has a preset header, a mode-specific central area, and a footer with mode, page, or parameter feedback. |
| FX, SEL, ENV, LFO, EDIT, GLO | Open the effects, envelope, LFO, edit, or global views. SEL selects an effect for reordering within FX. |
| HOME, SAVE, ARP, SEQ, PLAY/STOP, REC | HOME returns to the main view and a long press toggles Bluetooth. Holding SAVE saves the preset. The other four buttons operate the arpeggiator and sequencer. |
| Keybed | Plays notes. In factory EDIT, labeled keys select OP1–OP6, PIT, GLO, MONO, and POLY. |

The manual describes indicators for SAVE, ARP, SEQ, PLAY, STOP, REC, SEL, and HOME. The unit measures 161.5 × 96.5 × 28.6 mm and weighs 251 g. M-VAVE rates battery operation at around 12 hours and supports USB-C bus power. MIDI is available over USB-C, BLE, and 3.5 mm TRS MIDI IN. Audio is available from the built-in speaker and 3.5 mm output. The manual recommends standard TRS headphones. Factory effects include Filter, Reverb (Room, Hall, Plate), Delay, Distortion, Chorus, and Phaser. [FM-1 user manual](https://m.media-amazon.com/images/I/A1f3AttkBFL.pdf) · [M-VAVE product page](https://www.m-vave.com/product?id=fm-1)

## Terracotta control map

| Panel control | Terracotta behavior |
| --- | --- |
| MASTER | Main output level. |
| PRESETS | OSC1 footage. Each encoder step selects an adjacent register from `32′`, `16′`, `8′`, `4′`. |
| ALGORITHM | OSC2 footage, using the same four registers. Either octave button acts as a transpose modifier. |
| OCT−/OCT+ | Single-button presses shift the keyboard by octaves within ±3. Turning ALGORITHM with either button held changes transpose within ±12 semitones. The two-button reset restores both offsets to zero. |
| SELECT | Moves between the primary and secondary page of the current mode where a secondary page exists. |
| K1–K4 | Edit the parameters shown on the current page, one encoder per parameter. |
| ENV | Filter envelope. K1–K4 control Attack, Decay, Sustain, and Release in that order. |
| LFO | MOD. Phaser and chorus controls. |
| FX | SPACE. Lo-fi echo and reverb controls, including Hall. |
| EDIT | Oscillator waveforms, Sync, and glide. |
| GLO | MIDI channel, limiter, and other global settings. |
| PLAY/STOP | HOLD. Toggles note hold, with the PLAY indicator showing the active state. |
| REC | DELAY THROW. Hold REC to boost the delay send and feedback. On release, both return to their previous levels and the existing echo decays. The REC indicator follows the button. |
| SEQ | SYNC. Toggles the same oscillator Sync setting shown in EDIT, with state shown on the SEQ indicator. |
| ARP | KILL. Immediately silences sounding notes and clears held notes as an emergency action. Stored settings are preserved. |
| HOME | Returns to the performance view with cutoff, resonance, oscillator mix, and detune on K1–K4. |
| SAVE, SEL | Terracotta assignments are open. |
| Keybed | Plays notes at the current octave and transpose. |

The first page of each mode carries its main performance parameters. The TFT shows the current mode and page, labels and values for the active K1–K4 controls, and the footage value when either oscillator register changes. Mode feedback uses the screen, including for ENV, LFO, and FX. HOLD, DELAY THROW, and SYNC indicators continue to show their state across page and mode changes. The green PLAY indicator shows HOLD, and the TFT shows the transport state.

HOLD sustains released live notes on melodic tracks played directly from the panel, USB MIDI, or TRS MIDI. New notes join the sustained notes subject to the track's voice mode. Turning HOLD off releases the sustained notes that have no remaining key, pedal, or running step. The arpeggiator has its own latch. HOLD is off on power-up.

KILL turns HOLD off, stops playback and the count-in, and clears note ownership from the panel and MIDI. Voices fade in one audio block, and existing effect tails decay. A panel key left down through KILL can sound again after it is released and pressed. KILL preserves the current page and stored settings.

Hold SAVE and tap PLAY/STOP for the sequencer or song transport, or tap ARP to open or cycle the arpeggiator pages. Tap the second button before SAVE's long-press action. GLO + PLAY/STOP retains the transport restart gesture.

DELAY THROW works across pages and is momentary regardless of the FX layer's latch setting. Hold SAVE and press REC before SAVE's long-press action to access the recorder. Tap REC to arm or disarm recording and hold it for recording tools. On the piano roll, SEQ + REC selects step or live entry.

SYNC hard-syncs OSC2 to OSC1. The remaining encoder assignments and the primary behavior of SAVE and SEL remain design decisions.

## MIDI compatibility

M-VAVE publishes a separate stock MIDI control reference. The effect channel uses CC 0–23 in V15 and CC 70–93 in V16. The V16 blocks for reverb, delay, chorus, and phaser are CC 74–77, 78–81, 86–89, and 90–93, respectively. These numbers describe factory firmware. Terracotta's external MIDI map is open. [M-VAVE downloads](https://www.m-vave.com/download) · [V15 MIDI reference and V16 comparison](https://www.boog.ie/guides/fm-1/effects) · [V16 release summary](https://pianoandsynth.com/m-vave-fm-1-official-firmware-updated-v16-multitimbral-greater-polyphony-more/)

## Hardware validation

- Power on and play a phrase. Sweep cutoff and resonance from HOME, change both oscillator registers, and use DELAY THROW without changing pages. Hold a note while opening FX and returning with one press of HOME. Check that the sound continues through both page changes.
- Change OSC1 and OSC2 independently from more than one mode. Check all four registers, both octave modifiers, the two-button reset, and that the modifier gesture leaves OSC2 footage at its previous value.
- Enter ENV, MOD, SPACE, EDIT, and GLO with their dedicated buttons. Check each K1–K4 label against the parameter being edited and confirm SELECT changes pages within the current mode.
- Play with one hand on the keybed. Check reach to PLAY/STOP, REC, SEQ, and ARP, and confirm the three state indicators are visible in low light. Trigger KILL with a note held by HOLD and confirm it clears the note immediately.
- Confirm whether the target unit has encoder push switches. The required interactions use rotation and separate buttons.
- On the target firmware and hardware revision, confirm panel event and LED access, DSP support for the required effects, and the MIDI mappings used by any external integration.
