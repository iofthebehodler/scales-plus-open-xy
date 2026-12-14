# SCALES+ for Open-XY — v5

Hardware-tested parity port of OP-1 Field Scales v44, based on Scales Plus v4. Independent machine ID `scalesplus`; the original Scales can coexist. Requires Open-XY SDK 1.46 or newer with encoderTurns and noteSource support, targeting OP-XY OS 1.2.1.

| Encoder | SCALE | CHORD |
|---|---|---|
| 1 | KEY | CHORD |
| 2 | SCALE | QUALITY |
| 3 | FIT | VOICE |
| 4 | PLAY | PLAY |

WHITE is default, MUTE preserves native pitch and rejects out-of-scale notes. CHORD uses the pressed pitch as the root. The shared v44 scale_engine.h provides all 12 scales, 9 chord types, 6 qualities and 15 context-sensitive voicing candidates. The rounded edge-to-edge keyboard and palette use v44 geometry and colors; the menu retains neutral native XY typography. Three dots per side maximum indicate distinct sounding out-of-range pitches, blue first if a root is present. The old arp page is removed.

Settings persist per track/project through the SDK projectState interface. Old v4 project state is not migrated; v5 starts with its defaults. Relative encoder events edit the context-specific settings rather than stock parameter buckets. Live chord edits request Replace updates on held roots. Silent supplementary fingering is restricted to keyboard-source events. Unlike OP-1F, the SDK identifies releases by pitch alone, so simultaneous same-pitch inputs from different sources cannot be independently tracked by this player. Overlapping chord releases use the prior XY resound approach. Visual feedback uses planned notes, not measured audio. Hardware testing of the combined OS 1.2.1 build with CHORDI v26 was reported successful. Exact behavior with other firmware combinations is not guaranteed.

The v5 renderer uses eight dynamic menu texts and 192 static note-label vector nodes, preserving contrast without using unsupported player glyph-atlas resources.

## Screenshots and manual

**[Read the complete user manual](MANUAL.md)** · [Download v5 source release](https://github.com/iofthebehodler/scales-plus-open-xy/releases/tag/v5)

| SCALE — WHITE | SCALE — MUTE |
|---|---|
| ![WHITE mode](docs/images/scale-white.svg) | ![MUTE mode](docs/images/scale-mute.svg) |

**CHORD — extended voicing**

![CHORD mode](docs/images/chord.svg)

*Source-rendered interface previews from v5 artwork and display rules, not hardware photographs; menu typography may differ on device.*

## Chord controls

CHORD offers 3RD, TRIAD, 7TH, 6TH, MAJ7, 9TH, ADD9, 11TH and 13TH. QUALITY offers MAJ, MIN, DIM, AUG, SUS2 and SUS4. VOICE offers ROOT, INV1–INV3, OPEN, OPEN1, OPEN2, LOW, BASS, BASS1, BASS2, WIDE, DBL, DROP2 and DROP3, skipping duplicate or unavailable arrangements. In CHORD mode the root is the played pitch, independently of the scale setting. Adjust chord parameters while holding a trigger to hear the new chord. Press an already sounding chord tone on the physical keyboard for silent fingering feedback.

## Build

From an Open-XY SDK checkout supporting 1.46 or later:

```sh
python3 sdk.py test --machine /path/to/scales_xy_v5
python3 sdk.py build --machine /path/to/scales_xy_v5 --stock-os /path/to/os.ldr --out /path/to/output
```

Keep the known-good firmware and a stock OS backup. Test in isolation before adding to a combined firmware. `python3 artwork.py` regenerates the panel from the included v44 polygon geometry.

### Combined firmware compatibility

The local SCALES+ v5 palette-fix build was successfully tested on hardware with CHORDI v27 and the previously selected community collection on OP-XY OS 1.2.1, using the locally merged SDK 1.46 and expanded memory. CHORDI v27 changes its own Shift-menu voicing labels; it does not change SCALES+ source or its voicing menu. Reuse the known-good collection and machine layout, and ensure the SDK supports CHORDI's declared extended player text budget. Expanded memory is experimental and reduces the stock application heap; successful device testing does not establish stability under every workload.

## Desktop smoke tests

```sh
g++ -std=c++11 -O2 -Ihost_mock tests/scales.cpp -o /tmp/scales_xy_test
/tmp/scales_xy_test
```

Minimal mock SDK only. Native compilation and hardware testing succeeded using a locally merged SDK 1.46; the unmodified upstream SDK CI is a separate check. No firmware is included.

## Credits

Original player: https://github.com/MartinfraDD/scales/tree/47986121f401f7c95722626f5eae591918002d92

OP-1 Field v44: https://github.com/iofthebehodler/scales-open-field

SDK: https://github.com/etcetc000/open-xy

MIT license, see LICENSE.
