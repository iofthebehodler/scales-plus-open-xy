# Scales Plus for OP-XY

A scale quantizer, chord generator and tempo-synchronized arpeggiator for the Teenage Engineering OP-XY. Scales Plus is an enhanced fork of [MartinfraDD's original Scales player](https://github.com/MartinfraDD/scales), bringing back the musical and graphical improvements developed for the [OP-1 Field port](https://github.com/iofthebehodler/scales-open-field).

**Current version: v4.** The v4 combined firmware has been tested on an OP-XY. Scales Plus uses its own machine ID (`scalesplus`) and can coexist with the original Scales (`scales`).

## Download

**[Scales Plus v4 — Latest release](https://github.com/iofthebehodler/scales-plus-open-xy/releases/tag/v4)** | [Download source ZIP](https://github.com/iofthebehodler/scales-plus-open-xy/archive/refs/tags/v4.zip)

![Scales Plus main page](docs/images/scales-plus-main-page.png)

*Scales Plus v4 — Open-XY SDK preview.*

## User manual

### Quick start

Select Scales Plus from the player selection menu for a track. It transforms incoming notes before they reach the instrument: the scale and FIT settings determine the root note, CHORD and MODE determine the additional notes, and the arpeggiator optionally plays those notes in sequence.

On a fresh instance the defaults are C major, SCALE mode, CHORD OFF, FIT WHITE, RATE OFF, direction UP, normal gate length and one octave. With these settings, the white keys play the scale and the black keys are silent.

Try selecting Eb and PENT, then playing the white keys. Set CHORD to TRIAD to generate chords from those roots, or select MAJ in MODE to make every triad major. Switch pages and choose a non-OFF RATE to arpeggiate the resulting notes.

### Controls

| Encoder | Main page | Arpeggiator page |
|---|---|---|
| 1 (blue) | KEY | RATE |
| 2 (ochre) | SCALE | DIRECTION |
| 3 (grey) | MODE | LENGTH |
| 4 (red) | CHORD | RANGE |

Press any encoder without SHIFT to switch between the two pages. On the main page, hold SHIFT and turn encoder 3 to adjust **FIT** instead of MODE. Release SHIFT to return to the MODE display. FIT changes in discrete steps and stops at the ends of the list. The same keyboard graphic appears on both pages.

### KEY — tonal center

Choose C, Db, D, Eb, E, F, Gb, G, Ab, A, Bb or B. This sets the root of the selected scale. Changing KEY transposes the scale; it does not select a particular chord inversion.

### SCALE — scale selection

The following table gives the display abbreviation and the semitone offsets from the selected KEY. The offsets describe one octave of the scale.

| Display | Scale | Semitone offsets |
|---|---|---|
| MAJ | Major (Ionian) | 0, 2, 4, 5, 7, 9, 11 |
| MIN | Natural minor (Aeolian) | 0, 2, 3, 5, 7, 8, 10 |
| DOR | Dorian | 0, 2, 3, 5, 7, 9, 10 |
| PHR | Phrygian | 0, 1, 3, 5, 7, 8, 10 |
| LYD | Lydian | 0, 2, 4, 6, 7, 9, 11 |
| MIX | Mixolydian | 0, 2, 4, 5, 7, 9, 10 |
| LOC | Locrian | 0, 1, 3, 5, 6, 8, 10 |
| HMIN | Harmonic minor | 0, 2, 3, 5, 7, 8, 11 |
| MMIN | Melodic minor (ascending form in both directions) | 0, 2, 3, 5, 7, 9, 11 |
| PENT | Major pentatonic | 0, 2, 4, 7, 9 |
| MPENT | Minor pentatonic | 0, 3, 5, 7, 10 |
| BLUES | Minor blues | 0, 3, 5, 6, 7, 10 |

### FIT — note fitting

Hold SHIFT and turn encoder 3 on the main page.

| Setting | Behavior |
|---|---|
| NEAR | Keep in-scale notes unchanged; move other notes to the closest scale note. Ties resolve downward. |
| DOWN | Move out-of-scale notes down to the next available scale note. |
| UP | Move out-of-scale notes up to the next available scale note. |
| MUTE | Play only notes already in the selected scale; suppress all others. |
| WHITE | Map successive white keys to successive scale degrees; suppress black keys. |

WHITE is the default. In this mode, the mapping starts from a C anchor associated with the current keyboard range, with C mapped to the selected tonic in a nearby octave. For seven-note scales, the seven white keys cover one scale octave. For five- and six-note scales, the sequence wraps after five or six white keys respectively, so the mapped octave boundaries no longer coincide with the printed keyboard octaves. Use the displayed note labels rather than the physical key names.

For example, in C major with FIT NEAR, Db maps to C; with UP it maps to D; with MUTE it produces no note. In D major with WHITE, the white keys starting at C map to D, E, Gb, G, A, B, Db, then D. Notes outside the available MIDI pitch range are suppressed.

### MODE — chord quality

MODE determines the intervals used for the chord built above each fitted root note.

| Display | Quality | Third / fifth (semitones above the root) |
|---|---|---|
| SCALE | Scale-derived (diatonic) | Determined by the selected scale |
| MAJ | Major | 4 / 7 |
| MIN | Minor | 3 / 7 |
| DIM | Diminished | 3 / 6 |
| AUG | Augmented | 4 / 8 |
| SUS2 | Suspended second | 2 / 7 |
| SUS4 | Suspended fourth | 5 / 7 |

In SCALE mode, 3RD, TRIAD and 7TH stack every second scale degree. In C major, a triad on C gives C–E–G and a triad on D gives D–F–A. In MAJ mode the latter becomes D–Gb–A (Gb is the display's spelling for F#). Fixed qualities can introduce notes outside the selected scale: FIT constrains the root, not every generated chord tone.

With pentatonic or blues scales, SCALE mode uses the same degree-stacking rule, which can produce unconventional voicings. MODE has no audible effect with CHORD OFF.

### CHORD — chord size and extensions

| Display | Description | Maximum notes |
|---|---|---:|
| OFF | Fitted root only | 1 |
| 3RD | Root and third (or suspension) | 2 |
| TRIAD | Root, third, fifth | 3 |
| 7TH | Triad plus seventh | 4 |
| 6TH | Triad plus major sixth | 4 |
| MAJ7 | Triad plus major seventh | 4 |
| 9TH | Triad plus minor seventh and ninth | 5 |
| ADD9 | Triad plus ninth, without a seventh | 4 |
| 11TH | Ninth chord plus eleventh | 6 |
| 13TH | Eleventh chord plus thirteenth | 7 |

The third and fifth follow MODE. For ordinary 7TH in SCALE mode the seventh is scale-derived; in fixed modes it is 10 semitones above the root except DIM, which uses 9. Named extensions use conventional intervals: sixth = 9, major seventh = 11, minor seventh = 10, ninth = 14, eleventh = 17 and thirteenth = 21 semitones. This applies even in SCALE mode, so named extensions can introduce pitches outside the scale. Duplicate pitches are removed and tones above MIDI note 127 are omitted. The selected instrument's available polyphony may further limit the audible notes.

For example, C MAJ with 13TH produces C–E–G–Bb–D–F–A, with the extensions above the root octave.

### Arpeggiator page

Press an encoder to access RATE, DIRECTION, LENGTH and RANGE. The arpeggiator works with single fitted notes, generated chords or multiple held input notes. The note pool is deduplicated. Release held notes to remove them from the pool; release the last arpeggiated note to stop playback.

#### RATE

The rate is synchronized to the OP-XY tempo.

| Display | Interval |
|---|---|
| OFF | No arpeggiation; notes/chords play together |
| 1/4 | Quarter note |
| 1/4T | Quarter-note triplet |
| 1/8 | Eighth note |
| 1/8T | Eighth-note triplet |
| 1/16 | Sixteenth note |
| 1/16T | Sixteenth-note triplet |
| 1/32 | Thirty-second note |
| 1/32T | Thirty-second-note triplet |
| 1/64 | Sixty-fourth note |

Triplets play three notes in the duration of two corresponding straight notes. When switching between OFF and an active rate, release and re-press notes to start with a fresh note pool.

#### DIRECTION

| Display | Behavior |
|---|---|
| UP | Ascending pitch, wrapping to the lowest |
| DOWN | Descending pitch, wrapping to the highest |
| UP/DN | Ascending then descending without repeating the endpoints |
| U/R/D | Ascending then descending, repeating endpoints at direction changes |
| RAND | Random selection from the note pool; repeats are possible |
| ORDER | Notes in the order of held roots and their generated chord tones |

For a C–E–G triad over one octave, UP plays C–E–G repeatedly; UP/DN plays C–E–G–E–C…; U/R/D plays C–E–G–G–E–C–C….

#### LENGTH

| Display | Gate duration |
|---|---|
| STAC | Approximately 25% of each step |
| NORM | Approximately 55% |
| LEG | 100% |

The gate determines how long the arpeggiator holds each note, not the instrument's envelope or release time. Timing is rounded to the player's integer tick resolution.

#### RANGE

Choose 1 OCT, 2 OCT, 3 OCT or 4 OCT. Each additional octave repeats the pool 12 semitones higher, skipping duplicate pitches and pitches beyond the MIDI range. Chords with extensions may already span more than one octave; RANGE specifies octave repetitions rather than a strict maximum span.

### Reading the keyboard

The on-screen keyboard shows the notes mapped to the 24 physical keys at the current keyboard range. A note label indicates the fitted root that a key will play, not the entire generated chord.

- Blue indicates the selected tonic on keys mapped normally or in WHITE mode.
- Muted green indicates a currently emitted note pitch class, taking precedence over the other colors.
- Neutral grey indicates ordinary available notes.
- Darker grey indicates remapped notes in the non-WHITE fitting modes.
- Dark, unlabeled keys are unavailable.

Highlighting is by pitch class, so octave-equivalent keys can light together. The display reflects the player's emitted-note bookkeeping, not an audio meter. A chord tone outside the scale may not have a corresponding mapped key to highlight. The parameter captions and values retain neutral OP-XY colors.

### Saving settings

The main and arpeggiator parameters use the OP-XY's normal parameter storage. FIT is stored separately in per-track project state; save the project to preserve it. A fresh instance defaults to WHITE. This is not a device-wide preferences file. Project-state restoration should be checked when updating firmware, especially across revisions.

## Build and installation

Scales Plus is source code, not a standalone installable firmware or an Open-Field pack. It targets stock OP-XY OS 1.2.1 and requires Open-XY SDK 1.41 or later with its compatible toolchain.

Follow the [Open-XY build guide](https://github.com/etcetc000/open-xy/blob/main/docs/build.md) to obtain your own stock OS and prepare the SDK.

Clone this repository, then from the Open-XY SDK directory:

```sh
python3 sdk.py test --machine /path/to/scales-plus-open-xy
python3 sdk.py build \
  --machine /path/to/scales-plus-open-xy \
  --stock-os /path/to/stock-1.2.1/os.ldr \
  --out /path/to/builds/scales-plus
```

On macOS, if the preview compiler lacks WebAssembly support, install LLVM and LLD with Homebrew and pass `--cxx "$(brew --prefix llvm)/bin/clang++"` to the test command.

For an existing custom firmware, include all previously selected machines, retain the original Scales if desired, add Scales Plus, and pass the layout.json of your currently working firmware with `--layout`. Use the memory configuration appropriate to your selection; expanded memory is experimental and can reduce the application heap.

Back up projects and keep a known-working firmware and its corresponding content files before installing. In the developer menu enter MTP file-transfer mode, then use `python3 sdk.py device push /path/to/builds/scales-plus/candidate`. Once the transfer succeeds, exit file transfer, select the boot-menu option to write the OS to the boot partition, keep the unit powered and restart only after firmware written confirmation. See the SDK's [installation instructions](https://github.com/etcetc000/open-xy/blob/main/docs/build.md#5-install) for details. Do not distribute the proprietary stock or modified OS image.

## Testing and development

The included smoke test uses minimal mock SDK headers:

```sh
g++ -std=c++11 -O2 -Ihost_mock tests/scales.cpp -o /tmp/scales_xy_test
/tmp/scales_xy_test
```

The generated artwork is included. Run `python3 artwork.py` to regenerate it. Host and preview checks do not guarantee hardware compatibility.

Development history:
- v1: ported enhanced musical logic and custom display back to OP-XY; normal startup failed in the combined firmware.
- v2: independent machine identity introduced; normal boot and player presence confirmed on hardware.
- v3: keyboard compressed vertically and palette revised.
- v4: retained the shorter keyboard and blue/green note highlights while restoring neutral parameter colors; accepted after hardware testing.

## Credits and license

- Original player: [MartinfraDD/scales](https://github.com/MartinfraDD/scales), based on [commit 47986121](https://github.com/MartinfraDD/scales/tree/47986121f401f7c95722626f5eae591918002d92).
- Enhanced OP-1 Field port: [scales-open-field](https://github.com/iofthebehodler/scales-open-field), v20.
- SDK: [Open-XY](https://github.com/etcetc000/open-xy).

Distributed under the original [MIT license](LICENSE), copyright (c) 2026 Open-XY contributors. Unofficial community project, not affiliated with Teenage Engineering.
