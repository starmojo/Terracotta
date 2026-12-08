# Platform migration: from Felucca to Dinghy

**Status** · Proposed, 2026-12-08. Nothing has moved yet. This document records the decision, its reasons, and the order of work.

## Decision

Rebuild Terracotta as an application on [Dinghy](https://github.com/zvenson/dinghy) (v0.6.1, GPL-3.0) instead of continuing to strip Felucca. The voice, the control map, the TERRA visual language, and these specifications move. Felucca's groovebox layer stays behind.

## Why

Terracotta is one instrument ([Scope](../SPEC.md#scope)). Felucca is a four-part groovebox, and most of its application layer serves that groovebox.

- **Size.** `firmware/src` holds about 23,500 lines. The voice needs a small part: `eng_analog.c`, `voice.c`, parts of `fx.c`, `gfx.c`, `lcd.c`, and the main loop. Dinghy's example app, `dinghy.c`, is about 450 lines on a documented platform.
- **Friction.** Each Terracotta feature bends a Felucca structure:
  - the footage registers live in the DRV and KTR engine slots, so the Terracotta voice has no key tracking;
  - ALGORITHM was remapped, which hides the parts;
  - the Terracotta mode is a WAVE value inside ANALOG, so its preset shares a list with twelve Felucca sounds;
  - `NPART` sizes the sequencer, the project format, the backup, MIDI routing, and the second core.
- **Cost of stripping.** Removals break things silently. "ANALOG only" (0c77271) added stdio to `tests/hostsim.c`, so the browser emulator's wasm imported WASI and no longer loaded. Nobody noticed until 2026-12-08.
- **Upstream.** Felucca's development has ended. Dinghy is active (0.6.1 on 2026-11-26). It already carries the fixes that matter on current hardware:
  - the UC25HQ80 flash (0.5);
  - the newer ST7789V panel setup (0.6.1). Terracotta applied the same setup in c614d5a.
- **Ecosystem.** Dinghy firmwares install through the web installers and the [FM-1 Firmware Hub](https://thefirmwarehub.com). The same app also builds for the SMK-37.

## Candidates

| Option | For | Against |
| --- | --- | --- |
| Keep stripping Felucca | Work already done; anti-aliased UI; browser emulator; large test suite | ~20,000 lines to remove or bypass; tests mostly cover the groovebox; no upstream |
| **Dinghy (chosen)** | `app_audio` / `app_main` contract; documented chip rules; update, rescue, MIDI, USB audio, storage, backup kits; host mode; CI release; hub; SMK-37 | Simpler graphics (Terminus bitmap font, 240×64 canvas by default); no browser emulator; no second core |
| Fork FMEL-1 (Dinghy-based Mellotron, [v1.3](https://github.com/AntonioAltea/fmel-1/tree/v1.3)) | Tape echo, HALL/PLATE, sprite pipeline, browser emulator already on Dinghy | A Mellotron app to remove; its tapes are under a non-commercial licence and must not ship in Terracotta |

FMEL-1 is a source of parts, not a base. Its GPL code can be taken with credit. Its tapes (`firmware/gen/mel_tapes.h`) cannot.

## The Dinghy contract

The app provides `app_audio(int32_t *out, uint32_t n)` and `app_main(void)`. The audio callback runs in the audio interrupt with 256 stereo Q15 frames at 44.1 kHz into a zeroed buffer. The main loop must call `platform_poll()` every few milliseconds. `platform.c` owns:

- boot, the boot guard, and the crash screen;
- the updater, the USB rescue, USB-MIDI and TRS MIDI, and USB audio;
- the panel scan, LEDs, and the MASTER level;
- flash storage: settings, 8 blobs, and 8 slots, each with a CRC.

Rules that shape the port ([Dinghy RULES.md](https://github.com/zvenson/dinghy/blob/main/docs/RULES.md)):

- **Arithmetic.** Integers only: no `float`, no 64-bit division. Felucca's DSP already follows this.
- **Registers.** No hardware register access outside `hal/`.
- **Optimisation.** Build with `-Os`.
- **Audio time.** Stay under about half of the 5.8 ms audio budget.
- **Flash.** Save only while silent.

## What moves

| From Terracotta | To | Change |
| --- | --- | --- |
| `terra_render`, `terra_osc`, `terra_notes`, `analog_tap` (`firmware/src/eng_analog.c`) | `terracotta_voice.h` | Own parameter struct instead of `P_E0..P_E7`. Add hard sync, two glides, a filter ADSR, key tracking, and noise. Fix the glide dip (offsets applied on top of a gliding base pitch). |
| Note stack, paraphony, HOLD, KILL (`voice.c`, `seq.c`) | `terracotta_notes.h` | One voice, no parts. Keys and MIDI share one held-note stack. |
| Echo, chorus, phaser, HALL (`fx.c`) | `terracotta_fx.h` | Start from FMEL-1's `mel_fx.c` echo ("REPEATS darker and dirtier each time") and HALL, with credit. Keep DELAY THROW. |
| Control map and pages ([stage UI](terracotta-fm1-ui.md)) | `terracotta_ui.h` | Fixed button map. HOME, ENV, MOD, SPACE, EDIT, GLO with SELECT for secondary pages. No families, layers, menus, or songs. |
| TERRA palette, red-figure ornaments, HOME composition (`ui_graph.c`) | `terracotta_ui.h` | Port `orn_*` and `draw_terra_home`. See Graphics below. |
| Factory sound `TERRACOTTA` | `terracotta_presets.h` | Terracotta-only presets in blobs, with a format of our own. |
| [Synthesis](terracotta-synthesis.md) and [stage UI](terracotta-fm1-ui.md) specifications | `specs/` | Update the Felucca-specific parts (the starting point, SAVE fallbacks, transport) once each behavior moves. |

Dinghy kits to use:

- `kit_midi.h`: channel, pitch bend, sustain, CC 7, all notes off;
- `kit_backup.h`: backup over SysEx, with Terracotta's own tag;
- `kit_mirror.h`;
- `kit_clock.h`: only if the echo or an LFO syncs to tempo.

## What stays behind

- **Groovebox:** the sequencer, song chain, projects, motion, automation, the arpeggiator, and the four parts with the mixer.
- **Control layers:** the mod matrix, the perform layer, MIDI learn, user preset naming, and the menu system.
- **Platform pieces:** the second core and Felucca's installer page and backup format.
- **Tests:** Felucca's tests for these features.

If a sequencer or arpeggiator proves useful on stage, it returns later as a single-voice feature.

## Graphics

Dinghy draws with a Terminus bitmap font (16 and 32 px) and a canvas of 240×64 by default. Its `CV_MAX` can grow: a 240×124 strip costs 59 KB of the 336 KB pool. Terracotta's `gfx.c` (anti-aliased Inter Tight, rounded cards, palettes) comes from the same Felucca lineage and can be ported with its generators. FMEL-1's `tools/gen_sprites.py` adds animated, palette-indexed sprites.

Recommendation: port Terracotta's `gfx.c` and fonts first, so HOME keeps its current look. Use sprites for red-figure figures that animate while notes sound, as a later design step.

## Emulator and tests

- **Host mode.** Dinghy runs the same app on the computer: screen to PNG, sound to WAV, scripted keys, knobs, and MIDI. This replaces `ui_render` and the native audio checks.
- **Browser emulator.** Dinghy has none. FMEL-1's `web/emu` (`fm1_web.c`, `worklet.js`, `index.html`) runs a Dinghy app in the browser. Port it, and keep Terracotta's page styling.
- **New tests:**
  - voice pitch and paraphony assignment, including releasing either key and holding more than two;
  - HOLD, KILL, and DELAY THROW;
  - hard sync and glide;
  - the button map;
  - a reference render of `TERRACOTTA`;
  - HOME screenshots in TERRA.
- **Platform tests.** Dinghy's own tests (OTA, loader, flash maps, installer, backup) stay as they are.

## Phases

1. **Sound on Dinghy.**
   - Build: a new repository from the Dinghy template; `terracotta.c` with `app_audio`, `app_main`, the voice, and the keybed.
   - Exit: the host WAV of a C4 + G4 phrase matches today's paraphony; the host build and Dinghy's tests pass.
2. **Stage controls and HOME.**
   - Build: K1–K4 on HOME, both register encoders, octave and transpose, HOLD, KILL, DELAY THROW, the HOME screen in TERRA, the browser emulator.
   - Exit: the [hardware validation](terracotta-fm1-ui.md#hardware-validation) steps for HOME pass in the emulator.
3. **The Erebus voice.**
   - Build: hard sync with SYNC on SEQ, two glides, the filter ADSR, the lo-fi echo, chorus, phaser, HALL, and the ENV, MOD, SPACE, EDIT, and GLO pages.
   - Exit: the [synthesis validation](terracotta-synthesis.md#validation) phrases sound against the Erebus references.
4. **Storage and release.**
   - Build: presets in blobs, settings, backup, package identity, loader screen, CI release.
   - Exit: install, save, power cycle, restore, and return to stock firmware on a physical FM-1.
5. **Retire Felucca.**
   - Build: archive the Felucca-based tree; update `README.md`, `SPEC.md`, and `LICENSING.md`.

## Identity and licensing

- **License and credits.** Dinghy, FMEL-1, Felucca, and Terracotta are GPL-3.0. Keep every copyright header and `LICENSING.md` entry. Add Dinghy (zvenson), OberVave's kit, and FMEL-1 (Antonio Altea) for any code taken.
- **Package identity.** Pick an unused `FM-1_9NN` in `tools/build.py` (`BOARD_PREFIX`, `PRODUCT`). Known taken: 900 SLOOP, 91N Felucca, 93N sloopDX, 97N zp12, 98N, 99N Dinghy. Check the hub's list.
- **Data.** Set our own `STORE_MAGIC` in `store.h` and an SMK-37 `DATA_FAMILY`, so no other firmware's data loads as ours.
- **Loader screen.** `SCREEN_NAME` = `TERRACOTTA` and `SCREEN_COLOUR` = the TERRA theme in RGB565.

## Risks and open questions

- **Repository.** A new repository from the Dinghy template keeps a clean history. Moving the Felucca tree aside in this repository keeps one URL. Decide before phase 1.
- **Graphics port.** `gfx.c` expects Felucca's generated headers (`ui_fonts.h`, `ui_icons.h`, `ui_palettes.h`) and a 240×124 canvas. Check pool use and the draw time per frame.
- **CPU.** One voice with two oscillators, an SVF, echo, chorus, and HALL should fit in half the budget, but nobody has measured it. Measure in phase 1 with `fm1_ticks()`.
- **Hardware.** Terracotta has never run on a physical FM-1. Dinghy 0.3 was tested on hardware. Later Dinghy versions have been tested on the host, in OberVave, and in VIBE FM Link.
- **SMK-37.** Supported for free by the platform. Velocity and the extra controls need their own design pass and are out of scope here.
- **Uncommitted work.** On `terracotta-strip`, as of this report:
  - the red-figure HOME;
  - the emulator fix in `tests/hostsim.c`;
  - the meander `TODO(human)`.

  Commit them before the move so the design ports from a known state.

## Preparation

1. Install the toolchain from Dinghy's README (`tools/get_toolchain.sh`) and the JieLi AC79 SDK boot files that its packaging needs. Terracotta's `tests/run_tests.sh` stops at packaging on this machine because `AC79_SDK` is missing.
2. Build unchanged Dinghy (`./build.sh`) and run `tests/run_host.sh` and `tests/run_tests.sh` before changing anything.
3. Choose the repository strategy, the package identity, and `STORE_MAGIC`.
4. Optional: install FMEL-1 v1.3 or Dinghy on a spare FM-1 through the hub to confirm the platform on the target hardware revision.
