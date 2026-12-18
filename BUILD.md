# SCALES+ v8 — build and test

SCALES+ is distributed as a source machine, not a standalone firmware image. It targets OP-XY OS 1.2.1 and Open-XY SDK 1.46 or a compatible newer version. The CI workflow pins SDK commit `57fb873802beae38ff824ac4916f191b50299b62`. The maintainer reports v8 working on OP-XY. Preserve a stock OS backup and your previous working firmware.

## Test and compile

Clone or download the release source. From a compatible Open-XY SDK checkout, set MACHINE to the absolute path of the SCALES+ repository.

```sh
MACHINE=/path/to/scales-plus-open-xy
python3 sdk.py test --machine "$MACHINE"
python3 sdk.py compile --machine "$MACHINE" --out /path/to/module
```

The SDK preview requires a compiler with WebAssembly (wasm32) support. On macOS, if Apple's clang lacks that target, select Homebrew LLVM for preview compilation and Apple's Clang for desktop tests:

```sh
python3 sdk.py test --machine "$MACHINE" \
  --cxx "$(brew --prefix llvm)/bin/clang++" \
  --host-cxx /usr/bin/clang++
```

The SDK native compiler/toolchain is separate from the preview compiler. Follow the SDK's own setup instructions for obtaining compatible native tools.

## Combined firmware

```sh
python3 sdk.py build --machine "$MACHINE" \
  --stock-os /path/to/os.ldr --out /path/to/output
```

When using a previously verified community collection, reuse its compatible SDK, collection, layout and toolchain; add SCALES+ as a distinct machine (ID `scalesplus`). Do not replace original Scales or use an unrelated layout. Write to a new output directory. Expanded memory is experimental and reduces the stock application heap. A successful test does not establish stability under all workloads.

After a successful native rebuild and collection verification, install using the documented SDK device workflow, retaining the previous candidate for rollback.

```sh
python3 sdk.py device push /path/to/output/candidate
```

Test SCALE, TONES, CHORD and FIND, HDIM, root tracking, FIND inversion and ambiguity readouts, NAME/PLAY switching, project save/reload and held-note releases across modes. Verify encoder 1 selects ROOT in TONES, VOICE in CHORD and alternate chord interpretations in FIND. Encoder 3 selects CHORD in TONES and CHORD and is a readout only in FIND. SCALE remains unchanged. Brain-track encoder routing remains SDK-dependent and is not claimed fixed.

## Desktop regressions

From the SCALES+ source root:

```sh
for t in tests/*.cpp; do
  g++ -std=c++11 -O2 -Wall -Wextra -Werror -Ihost_mock "$t" -o /tmp/scalesplus_test &&
  /tmp/scalesplus_test || exit 1
done
```

`python3 artwork.py` regenerates the panel fragment deterministically.
