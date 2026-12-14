# SCALES+ — User manual (v5)

SCALES+ is a note player for Teenage Engineering OP-XY, derived from MartinfraDD's original Scales and the OP-1 Field v44 port. Select **SCALES PLUS** in the player menu on an instrument track. It transforms notes before they reach the instrument; it is not a synth or effect.

## Quick start

Turn encoder 4 to choose SCALE or CHORD. A fresh instance starts in SCALE, C major, WHITE; the retained chord defaults are TRIAD, MAJ, ROOT. Turn the encoders to change the displayed settings; there is no second page or arpeggiator.

| Encoder | SCALE | CHORD |
|---|---|---|
| 1 | KEY | CHORD |
| 2 | SCALE | QUALITY |
| 3 | FIT | VOICE |
| 4 | PLAY | PLAY |

### SCALE mode

![WHITE mode preview](docs/images/scale-white.svg)

KEY sets the tonic (C, Db, D, Eb, E, F, Gb, G, Ab, A, Bb, B). SCALE sets the interval pattern. FIT determines how input notes are mapped.

- **WHITE** (default): maps successive physical white keys to successive scale degrees, anchored at physical C. Black keys are silent. Five- and six-note scales wrap after their own number of degrees rather than seven; follow the on-screen labels.
- **MUTE**: keeps input pitches unchanged and silences notes outside the chosen scale.

![MUTE mode preview](docs/images/scale-mute.svg)

| Display | Scale | Semitone offsets |
|---|---|---|
| MAJ | Major | 0 2 4 5 7 9 11 |
| MIN | Natural minor | 0 2 3 5 7 8 10 |
| DOR | Dorian | 0 2 3 5 7 9 10 |
| PHR | Phrygian | 0 1 3 5 7 8 10 |
| LYD | Lydian | 0 2 4 6 7 9 11 |
| MIX | Mixolydian | 0 2 4 5 7 9 10 |
| LOC | Locrian | 0 1 3 5 6 8 10 |
| HMIN | Harmonic minor | 0 2 3 5 7 8 11 |
| MMIN | Melodic minor (ascending form) | 0 2 3 5 7 9 11 |
| PENT | Major pentatonic | 0 2 4 7 9 |
| MPENT | Minor pentatonic | 0 3 5 7 10 |
| BLUES | Minor blues | 0 3 5 6 7 10 |

Try D MIN with WHITE: starting at physical C, the white keys play D, E, F, G, A, Bb, C, then D. Switch to MUTE to play those pitches in their ordinary physical positions.

### CHORD mode

![CHORD mode preview](docs/images/chord.svg)

Every input pitch can be a chord root, independent of the SCALE settings. Hold a trigger while turning CHORD, QUALITY or VOICE to regenerate its chord using its original pitch and velocity. Changing PLAY selects the other operating mode; the two sets of settings are retained separately.

| CHORD | Structure | Base tones |
|---|---|---:|
| 3RD | Root and third or suspension | 2 |
| TRIAD | Root, third, fifth | 3 |
| 7TH | Triad and seventh | 4 |
| 6TH | Triad and major sixth | 4 |
| MAJ7 | Triad and major seventh | 4 |
| 9TH | Triad, minor seventh, ninth | 5 |
| ADD9 | Triad and ninth | 4 |
| 11TH | Ninth chord and eleventh | 6 |
| 13TH | Eleventh chord and thirteenth | 7 |

QUALITY changes the third and fifth when present:

| QUALITY | Third | Fifth |
|---|---:|---:|
| MAJ | 4 | 7 |
| MIN | 3 | 7 |
| DIM | 3 | 6 |
| AUG | 4 | 8 |
| SUS2 | 2 | 7 |
| SUS4 | 5 | 7 |

Intervals are in semitones. Named extensions use fixed intervals: sixth 9, major seventh 11, minor seventh 10, ninth 14, eleventh 17, thirteenth 21. The ordinary DIM 7TH uses a diminished seventh (9 semitones). C MAJ 13TH produces C–E–G–Bb–D–F–A before voicing.

### VOICE

| Setting | Arrangement |
|---|---|
| ROOT | Root position |
| INV1, INV2, INV3 | Raise the lowest tone above the remaining chord, repeatedly |
| OPEN, OPEN1, OPEN2 | Open root position or inversions by raising an inner tone |
| LOW | Lower the root one octave |
| BASS, BASS1, BASS2 | Add a low root to root position or an inversion |
| WIDE | Lower the root and raise an inner tone |
| DBL | Add an upper root |
| DROP2, DROP3 | Lower the second- or third-highest tone one octave |

The menu skips unavailable and duplicate arrangements. If a chord or quality change makes the current voicing unavailable, it returns to ROOT. Up to eight distinct pitches may be generated; duplicate pitches are removed and pitches outside MIDI 0–127 are omitted. The instrument's available polyphony may limit how many are actually audible.

### Fingering practice

Hold a chord trigger, then press a physical key matching an already sounding pitch. The additional key highlights blue without retriggering or adding a note. Release it normally. A supplementary key remains silent until released, including when the original trigger is released. This behavior is restricted to physical keyboard-source events; incoming MIDI and pattern notes are not treated as practice fingers.

## Reading the keyboard

The diagram follows the physical two-octave F-to-E keyboard. In SCALE mode labels show mapped pitches; in CHORD mode they show native pitches.

| Color | SCALE | CHORD |
|---|---|---|
| Light blue | Sounding mapped pitch | Held physical key or sounding root pitch class |
| White | Available tonic | Other sounding chord tone |
| Light grey | Other available note | — |
| Dark grey | Muted/unavailable key | Inactive key |

Highlights refer to exact pitches, except root coloring uses the pitch class of an actual sounding chord tone. In CHORD mode up to three dots on each side show distinct sounding pitches outside the displayed range: left below, right above. A blue first dot indicates a root pitch class on that side; other dots are white. More than three pitches on one side are capped at three dots. The screen reflects the player's planned note state, not measured audio.

The illustrations are source-rendered examples using the v5 artwork and display rules, not photographs or native device captures. Menu typography may differ from the hardware.

## Saving and compatibility

Settings are stored per track/project through the Open-XY project state interface. Save your project to retain them. The v4 state format is not migrated; v5 starts with defaults when old state is encountered. The original Scales and SCALES+ can coexist under separate machine IDs. The SDK identifies releases by pitch alone, so simultaneous same-pitch notes from different sources cannot be independently tracked. Overlapping chord releases may cause remaining roots to be retriggered.

## Installation

Requires OP-XY OS 1.2.1 and Open-XY SDK 1.46 or later. SCALES+ is source code, not a standalone firmware. Use the [Open-XY build instructions](https://github.com/etcetc000/open-xy/blob/main/docs/build.md) and [v5 release](https://github.com/iofthebehodler/scales-plus-open-xy/releases/tag/v5). Back up projects and keep a known-good firmware and its matching content files. When rebuilding an existing collection retain its machine selection and layout. The [catalog submission](https://github.com/etcetc000/open-xy/pull/811) is subject to maintainer approval.

## Credits

Original player: [MartinfraDD/scales](https://github.com/MartinfraDD/scales). Enhanced engine and visual design: [OP-1 Field Scales v44](https://github.com/iofthebehodler/scales-open-field). SDK: [Open-XY](https://github.com/etcetc000/open-xy). [MIT license](LICENSE).
