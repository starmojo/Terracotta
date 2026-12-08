# Terracotta synthesis

Terracotta targets the sound and playing response of a two-oscillator Dreadbox Erebus. The working reference is the Erebus Reissue because its two-oscillator architecture fits the established FM-1 control map. Its defining features are independent oscillator pitch, two-note paraphony, a resonant low-pass filter, and lo-fi echo. [Dreadbox Erebus Reissue](https://dreadbox-fx.com/erebus-re/) · [Erebus Reissue owner's manual](https://files.kraftmusic.com/media/ownersmanual/Dreadbox_Erebus_Owners_Manual.pdf)

## Signal path and playing behavior

**OSC1 + OSC2 → mixer → shared resonant low-pass filter → shared amplifier → lo-fi echo → output**

- **Oscillators.** Independent waveforms, footage, and glide times, with oscillator blend and OSC2 fine detune. Hard sync resets OSC2 from OSC1.
- **Note assignment.** Both oscillators follow the same key when a single note is held. In paraphonic legato, OSC1 follows the lowest key and OSC2 the highest, including when more than two keys are held. Their mix passes through one filter and one amplifier. The shared envelope starts on the first key and releases after the last key is lifted.
- **Filter and envelopes.** A resonant two-pole low-pass filter with cutoff and resonance controls shapes both oscillators. A filter ADSR with adjustable depth shapes cutoff independently of the amplifier's attack and release. The [stage UI](terracotta-fm1-ui.md) gives the filter ADSR its own page and calls for quick access to cutoff and resonance.
- **Echo.** Adjustable time, feedback, and mix. Darker, progressively degraded repeats give the echo its lo-fi character. DELAY THROW makes the echo available as a live gesture. Chorus, phaser, and Hall reverb are Terracotta performance effects.

## Felucca starting point

The Terracotta mode extends Felucca's `ANALOG` engine. The mode uses one voice in LEGATO and derives the oscillator pitches from the held-note stack so the filter and amplifier state are shared. Each oscillator offers saw, square, and triangle with 32′, 16′, 8′, and 4′ registers. The factory `TERRACOTTA` sound starts with saw 8′ and square 16′, an 8-cent OSC2 detune, and light saturation in the oscillator mixer. The mode and preset are appended to preserve existing values and preset indices. Independent glide, oscillator hard sync in Terracotta mode, and the final envelopes and effects remain design goals. [Felucca ANALOG renderer](https://github.com/hugelton/Felucca-Engines/blob/main/src/eng_analog.c)

## Validation

- Play a single note, add a second, and release either note. Check oscillator pitch assignment in unison and paraphonic modes and sweep the shared cutoff while both notes sound.
- Listen to a dry detuned bass, a hard-sync lead with a filter sweep, and a short phrase through the lo-fi echo. Compare those three behaviors with the reference at matched output level.
