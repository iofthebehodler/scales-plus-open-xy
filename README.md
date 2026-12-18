# SCALES+ for Open-XY — v8

Four-mode note player based on OP-1 Field SCALES v60 and the hardware-tested SCALES+ v5. Independent machine ID `scalesplus`; the original Scales can coexist. Requires Open-XY SDK 1.46 or a compatible newer SDK with encoderTurns and noteSource support, targeting OP-XY OS 1.2.1. Distributed as source; no stock or patched firmware is included.

## Four modes

v8 matches the encoder order of Open-Field SCALES v60: ROOT or VOICE is now in column 1, QUALITY in column 2, and CHORD in column 3. SCALE and PLAY are unchanged.

| Encoder | SCALE | TONES | CHORD | FIND |
|---|---|---|---|---|
| 1 | KEY | ROOT | VOICE | ROOT (alternate matches) |
| 2 | SCALE | QUALITY | QUALITY | QUALITY (readout) |
| 3 | FIT | CHORD | CHORD | CHORD (readout) |
| 4 | PLAY | PLAY | PLAY | PLAY / NAME (chord symbol) |

- **SCALE:** 12 scales, WHITE key remapping and chromatic MUTE fitting.
- **TONES:** individual chord tones assigned to successive white keys in ascending pitch order; shared CHORD/QUALITY with CHORD, independent manual ROOT that follows the most recently triggered chord.
- **CHORD:** nine chord types through 13ths, 15 context-sensitive voicing candidates, live chord regeneration and silent supplementary fingering. HDIM is available with 7TH only.
- **FIND:** chromatic pass-through and exact held-pitch-class chord recognition, including inversions, conventional chord symbols under the NAME label, a subdued inversion readout beneath the fourth column, and centered dots for alternative interpretations (encoder 1 selects). No additional notes generated.

The musical engine is shared verbatim with Field v60. Keyboard colors follow v58, while the existing neutral OP-XY menu typography and key geometry are retained. Diminished and half-diminished symbols use small vector shapes rather than assuming Unicode stock-font support. Long chord names are scaled to fit their menu column.

Projects saved with v5's eight-byte settings format are migrated; v6, v7 and v8 share the same nine-byte settings format with the new modes, ROOT and HDIM support. Older v5 cannot restore the newer settings format; retain your known-good firmware and project backup.

The SDK identifies releases by MIDI pitch alone, so simultaneous same-pitch inputs from different sources cannot be tracked separately. Overlapping releases use the prior v5 resound policy. Visual state represents planned notes, not measured audio. Brain-track encoder handling depends on the SDK and is not fixed or verified by this port.

## Testing and building

**[User manual](MANUAL.md)** · [Build instructions](BUILD.md) · [Release notes](RELEASE_NOTES.md) · [Releases](https://github.com/iofthebehodler/scales-plus-open-xy/releases)

```sh
for t in tests/*.cpp; do
  g++ -std=c++11 -O2 -Wall -Wextra -Werror -Ihost_mock "$t" -o "/tmp/scales_xy_v8_test" &&
  /tmp/scales_xy_v8_test || exit 1
done
```

All v8 desktop regression tests pass against the mock SDK with UndefinedBehaviorSanitizer, including all 24,576 FIND mask/bass cases, 516 canonical chord labels, 2,316 matched chord/bass inversion readouts, 929,280 TONES mappings, 96,384 voicing cases, and live encoder, note ownership, migration and display tests. Player state remains 1,842 bytes of the SDK's 2,048-byte budget. The maintainer reports successful compilation, installation and operation of v8 on OP-XY. Independent pinned-SDK CI and hardware verification are separate checks. No new native-resource requirements.

## Graphics

The v5 source-rendered previews below are retained as historical references, not photographs or verified v8 screenshots.

| SCALE — WHITE | SCALE — MUTE |
|---|---|
| ![v5 WHITE](docs/images/scale-white.svg) | ![v5 MUTE](docs/images/scale-mute.svg) |

![v5 CHORD](docs/images/chord.svg)

`python3 artwork.py` regenerates the v8 panel from the included key geometry. The v5 illustrations show the earlier display only, not the current menu layout.

## Credits

Original player: https://github.com/MartinfraDD/scales/tree/47986121f401f7c95722626f5eae591918002d92

OP-1 Field SCALES v60: https://github.com/iofthebehodler/scales-open-field

SDK: https://github.com/etcetc000/open-xy

MIT license, see LICENSE.
