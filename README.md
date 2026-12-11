# Scales Plus for Open-XY — v4

Development build of the enhanced Scales player, adapted from the OP-1 Field v20 port and MartinfraDD's original Open-XY player (MIT). Requires Open-XY SDK 1.41 or later, targeting OP-XY OS 1.2.1. This is source, not installable firmware.

## Controls

| Encoder | Main page | Arpeggiator page |
|---|---|---|
| 1 | KEY | RATE |
| 2 | SCALE | DIRECTION |
| 3 | MODE | LENGTH |
| 4 | CHORD | RANGE |

Press any encoder without Shift to toggle pages. On the main page, hold Shift and turn encoder 3 to edit FIT. White-key fitting is the default. FIT is kept in per-track project state; the remaining parameters use stock storage. Save the project to retain its state. No global settings file is written.

The mapped keyboard uses the OP-1 Field v20 palette for disabled, remapped, ordinary, root and active pitches, with a 25% shorter keyboard. Note highlighting is by pitch class, so octave-equivalent keys can illuminate. The display reads the player's emitted-note bookkeeping, not an audio measurement. The native font is UniversNextPro-Light. Both pages share the keyboard graphic. Parameter captions and values retain the original v2 neutral colors.

## Build and test

From an up-to-date Open-XY checkout:

```sh
python3 sdk.py test --machine /path/to/scales_xy_v4
python3 sdk.py build --machine /path/to/scales_xy_v4 --stock-os /path/to/os.ldr --out /path/to/output
```

Use a copy of your own stock OS and keep the existing layout and firmware backups. This uses the independent machine ID `scalesplus`; retain the original `scales` machine in the same build. v1 failed normal boot; v2 booted successfully with the independent identity; v4 changes only graphics. Follow the SDK's install instructions. The generated artwork is included; `python3 artwork.py` regenerates it.

Local smoke tests (using minimal mock SDK headers, not a full SDK integration test):

```sh
g++ -std=c++11 -O2 -Ihost_mock tests/scales.cpp -o /tmp/scales_xy_test
/tmp/scales_xy_test
```

Checks cover FIT default, relative Shift detents, saturation, save/load/reset, seven-note chords, all scale/chord/quality combinations across MIDI pitches, arpeggiator timing and display captions. v4 SDK build, preview and physical device tests are outstanding. Verify page switches, keyboard readability, all chord modes, overlapping releases, stop/reset behavior, and FIT after saving/reopening projects on hardware before publishing.

## Credits

Original player: https://github.com/MartinfraDD/scales/tree/47986121f401f7c95722626f5eae591918002d92

Enhanced Open-Field v20: https://github.com/iofthebehodler/scales-open-field

SDK: https://github.com/etcetc000/open-xy

MIT license, see LICENSE.
