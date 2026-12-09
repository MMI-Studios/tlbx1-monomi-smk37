# TLBX MonoMI for SMK-37 Pro

![Static Badge](https://img.shields.io/badge/Version-0.1.0-orange)

See [CHANGELOG.md](CHANGELOG.md) for consolidated changes and current MIDI/updater limitations.

A standalone monophonic three-oscillator instrument adapted from desktop TLBX-1
MonoMI, with locally owned SMK platform sources and the shared firmware controls.

- Three sine/triangle/saw/pulse oscillators with enable, octave, detune, mix and PWM.
- Two filters with bypass, five modes, cutoff/resonance, morph, pre/post drive and envelope-driven saturation.
- Amp and two filter ADSRs; shared/independent filter envelopes and serial/parallel routing.
- Three LFOs with fifteen targets, five shapes, rate/depth and tempo sync.
- Last-note priority, held-key fallback, MIDI, Hold/sustain and pitch/mod wheels.
- One live-editable 128-step note sequence across eight pages, randomization masks,
  eight factory sounds and shared distortion/chorus/delay/reverb.
- Hardware-layout simulator, browser project files and dedicated 985 packaging.

The C filters approximate the desktop FunDSP filters. This is not a claim of
sound parity or hardware acceptance. See [status](docs/STATUS.md),
[controls](docs/CONTROLS.md) and [installation](docs/INSTALL.md).

## Build

Use Linux/WSL with Python 3, a C compiler, Node.js, Zig 0.13.0 and the JieLi
pi32v2 Linux toolchain. Compiler binaries and official stock firmware are external
prerequisites; all source dependencies are included here.

```sh
python3 tools/build.py test
ZIG=/path/to/zig python3 tools/build.py wasm
JIELI_TOOLCHAIN=/path/to/toolchain python3 tools/build.py smk
node tools/package.mjs --stock '/path/to/SMK-37 Pro_016.fwsc'
```

From this directory, `python -m http.server 8798 --bind 127.0.0.1` serves the
simulator at http://127.0.0.1:8798/web/ and updater at
http://127.0.0.1:8798/web/update.html. Click Enable audio in the simulator.
The parent launcher's `/monomi/` route uses the same files.

GPL-3.0-only; retain [attribution](LICENSING.md). MonoMI has its own local Git
repository on `main`; see [repository boundaries](docs/REPOSITORY.md) for
publication and parent integration. Build outputs and stock inputs are ignored.
