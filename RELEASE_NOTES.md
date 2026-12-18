# SCALES+ v8

Aligns the menu and physical encoders with OP-1 Field SCALES v60.

- TONES: ROOT / QUALITY / CHORD / PLAY.
- CHORD: VOICE / QUALITY / CHORD / PLAY.
- FIND: ROOT / QUALITY / CHORD / PLAY or NAME. Encoder 1 selects alternate interpretations; 2 and 3 are readouts only.
- SCALE and all musical behavior, keyboard colors, neutral menu typography, inversion indicators and saved settings are unchanged.
- No changes to the SDK resources, machine identity or state layout.
- Both desktop regression suites pass with warnings-as-errors and UBSan. The maintainer reports successful compilation, installation and operation on OP-XY; independent verification remains separate.

# SCALES+ v7 

- FIND displays NAME instead of PLAY for a recognized chord, returning to PLAY / FIND when no chord matches.
- A neutral grey ROOT or INV 1–INV 6 readout appears below the keyboard, centered on menu column 4; centered ambiguity dots are unchanged.
- The inversion is computed from the lowest held pitch relative to the selected chord interpretation, using chord-degree order, not pitch-class order.
- No musical engine, input handling, settings format or palette changes. The new display has one additional text slot.
- Host tests against mock and pinned SDK 1.46 headers pass, including 2,316 matched chord/bass readouts. The maintainer reports a successful local build; independent verification remains separate.

# SCALES+ v6 

Aligns SCALES+ with OP-1 Field SCALES v58 while retaining the OP-XY machine identity, layout, neutral menu and SDK 1.46 target.

- PLAY order SCALE → TONES → CHORD → FIND.
- HDIM for 7TH only, with existing DIM fully diminished seventh unchanged.
- TONES: ascending chord pitches, one per physical white key. Shared CHORD/QUALITY; manual ROOT follows the most recently triggered chord.
- FIND: exact chromatic chord recognition, inversions, conventional case-sensitive notation, degree/slashed-degree vector symbols and centered ambiguity dots.
- v58 key palette; existing blue and neutral OP-XY menu retained.
- v5 project-state migration, new settings persisted independently per track.

Host regressions and real pinned SDK header checks pass. v6 was superseded by v7. No claim of Brain-track support beyond the existing SDK behavior.
