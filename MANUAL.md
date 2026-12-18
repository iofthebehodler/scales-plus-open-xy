# SCALES+ — User manual (v8)

SCALES+ is a note player for Teenage Engineering OP-XY, derived from MartinfraDD's original Scales and the OP-1 Field v60 port. Select **SCALES PLUS** in the player menu on an instrument track. It transforms notes before they reach the instrument; it is not a synth or effect.

## Quick start

Turn encoder 4 to choose SCALE → TONES → CHORD → FIND. A fresh instance starts in SCALE, C major, WHITE; the retained chord defaults are TRIAD, MAJ, ROOT. Turn the encoders to change the displayed settings; there is no second page or arpeggiator.

| Encoder | SCALE | TONES | CHORD | FIND |
|---|---|---|---|---|
| 1 | KEY | ROOT | VOICE | ROOT (alternate matches) |
| 2 | SCALE | QUALITY | QUALITY | QUALITY (readout) |
| 3 | FIT | CHORD | CHORD | CHORD (readout) |
| 4 | PLAY | PLAY | PLAY | PLAY / NAME (chord symbol) |

### SCALE mode

![v5 WHITE mode illustration](docs/images/scale-white.svg)

KEY sets the tonic (C, Db, D, Eb, E, F, Gb, G, Ab, A, Bb, B). SCALE sets the interval pattern. FIT determines how input notes are mapped.

- **WHITE** (default): maps successive physical white keys to successive scale degrees, anchored at physical C. Black keys are silent. Five- and six-note scales wrap after their own number of degrees rather than seven; follow the on-screen labels.
- **MUTE**: keeps input pitches unchanged and silences notes outside the chosen scale.

![v5 MUTE mode illustration](docs/images/scale-mute.svg)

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

### TONES mode

Select a chord type and quality with encoders 3 and 2, then set its ROOT with encoder 1. Each physical white key plays one pitch from the chord's distinct pitch classes, ascending from the root across repeated octaves. Black keys are silent. ROOT also follows the last triggered CHORD root, except silent practice fingers. CHORD and QUALITY are shared with CHORD, while CHORD voicing remains stored separately. TONES ignores VOICE and retains a held note's original mapped pitch until release.

### CHORD mode

![v5 CHORD mode illustration](docs/images/chord.svg)

Every input pitch can be a chord root, independent of the SCALE settings. Encoder 1 selects VOICE, encoder 2 selects QUALITY and encoder 3 selects CHORD. Hold a trigger while turning CHORD, QUALITY or VOICE to regenerate its chord using its original pitch and velocity. Changing PLAY selects another mode; CHORD and QUALITY are shared with TONES.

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
| HDIM (7TH only) | 3 | 6 |
| AUG | 4 | 8 |
| SUS2 | 2 | 7 |
| SUS4 | 5 | 7 |

Intervals are in semitones. Named extensions use fixed intervals: sixth 9, major seventh 11, minor seventh 10, ninth 14, eleventh 17, thirteenth 21. The ordinary DIM 7TH uses a diminished seventh (9 semitones); HDIM uses a minor seventh (10 semitones). Leaving 7TH with HDIM selected changes QUALITY to DIM. C MAJ 13TH produces C–E–G–Bb–D–F–A before voicing.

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

## FIND mode

Play any combination of chromatic keys, including black keys. All played pitches pass through unchanged. When at least three distinct held pitch classes match a known chord, CHORD, QUALITY and ROOT become informational readouts and PLAY temporarily becomes NAME and displays its conventional symbol (e.g. Am7, DbM7, B°7, Bø7). When no chord matches, PLAY reads FIND and the other values show dashes.

FIND recognizes inversions, so the highlighted blue harmonic root need not be the lowest held pitch. The centered readout below column 4 displays ROOT or INV 1–INV 6 according to which harmonic chord tone is the lowest sounding pitch. Extended-chord numbers follow harmonic degree order (root, third or suspension, fifth, seventh or sixth, then extensions); a doubled pitch class uses the earliest matching degree. The readout is hidden when no chord is recognized or when leaving FIND. If more than one root interpretation is valid, the centered dots show the alternatives; turn encoder 1 to select one (encoders 2 and 3 are readouts only). The lowest held pitch is preferred as root when valid. The selected interpretation resets when the pitch-class set or bass pitch class changes. FIND does not change CHORD/TONES settings and is not restricted by their ROOT, CHORD or QUALITY settings. For example C–E–G–A may be recognized as C6 or Am7; selecting Am7 with C as the lowest note displays INV 1. A C major seventh chord with B as the lowest note displays INV 3. For chords with upper extensions, slash-chord notation is also common; the numbered readout indicates the harmonic degree used as bass.

## Reading the keyboard

The diagram follows the physical two-octave F-to-E keyboard. In SCALE and TONES labels show mapped pitches; in CHORD and FIND they show native pitches.

| Color | SCALE / TONES | CHORD / FIND |
|---|---|---|
| Light blue | Sounding mapped pitch | CHORD trigger/finger and sounding root; FIND recognized root |
| Light grey (#C0C0C0) | Available tonic/root | Selected interpretation dot |
| Medium grey (#909090) | Other mapped note | — |
| Pale grey (#B8B8B8) | — | Other sounding chord/held notes |
| Dark grey | Muted/unavailable key | Inactive key |

CHORD out-of-range dots appear on the left/right below the keyboard (three per side maximum). FIND uses a separate centered ambiguity dot group. The screen reflects planned note state, not measured audio.

Illustrations are historical v5 source-rendered examples, not actual v8 screenshots.

## Saving and compatibility

Settings persist per track/project, with migration from v5's format. v6, v7 and v8 use the same project-state format and save all four modes, ROOT and HDIM. v5 cannot read the newer settings format; keep a backup. Existing SDK release-by-pitch and overlapping-note limitations remain. Brain-track encoder behavior is SDK-dependent.

See [BUILD.md](BUILD.md) for the native compilation and combined-firmware workflow. Build the player using a compatible Open-XY SDK and retain a known-good firmware backup.

## Credits

Original Scales: https://github.com/MartinfraDD/scales

OP-1 Field SCALES v60: https://github.com/iofthebehodler/scales-open-field

Open-XY SDK: https://github.com/etcetc000/open-xy

MIT license.
