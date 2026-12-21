# TLBX MonoMI for SMK-37 Pro

![Static Badge](https://img.shields.io/badge/Version-0.3.1-orange)

## Switching SMK instruments

All seven instruments share one hardware bank. Compatible updates preserve it. Before switching or migrating, use **Back up saved data** with the original firmware running. A `-complete-` file includes all persistent user audio for Animate, SynDRM, HexR or Tape-Deck. Other instruments save patches and settings only. Unsaved edits, live Tape-Deck recordings and browser projects are excluded. Confirming a switch erases previous banks, settings and user audio.

Use the [updater](web/update.html) with one keyboard connected. After restart, use **Finish storage setup** if needed. Restore a matching backup with the updated browser and firmware. The updater checks the file and restores the bank, then restores and verifies audio in the original slots. Empty slots in a complete backup clear the corresponding overrides. Older patch-only files leave audio untouched. If interrupted, keep the file and retry the full restore. Restart to reload settings.

## GitHub firmware releases

Set the Actions variable `SMK37_V016_URL` to a direct public HTTPS download of the [official V016 input](assets/stock/README.md). Use a URL without credentials because pull requests can read it. The workflow verifies the stock hash and requires the JieLi 20260730.1 tools on GitHub-hosted Linux.

Set `package.json` to X.Y.Z and target `release/X.Y.Z`. PRs build the proposed merge and retain the portable update and checksum as Actions artifacts. After merging, push tag `vX.Y.Z` at the release commit. Branch pushes with a matching tag and tag pushes publish `TLBX-MonoMI-SMK37-Firmware-X.Y.Z.bin` and its SHA-256 file to the GitHub Release. Different existing assets are never overwritten. The raw candidate and stock file are excluded.

See [CHANGELOG.md](CHANGELOG.md) for consolidated changes and current MIDI/updater limitations.

A standalone monophonic three-oscillator instrument adapted from desktop TLBX-1 MonoMI, with locally owned SMK platform sources and the shared firmware controls.

- Three sine/triangle/saw/pulse oscillators with enable, octave, detune, mix and PWM.
- Two filters with bypass, five modes, cutoff/resonance, morph, pre/post drive and envelope-driven saturation.
- Amp and two filter ADSRs; shared/independent filter envelopes and serial/parallel routing.
- Three LFOs with fifteen targets, five shapes, rate/depth and tempo sync.
- Last-note priority, held-key fallback, MIDI, Hold/sustain and pitch/mod wheels.
- One live-editable 128-step note sequence across eight pages, randomization masks, 64 factory sounds and shared distortion/chorus/delay/reverb.
- Hardware-layout simulator, browser project files and dedicated 985 packaging.

The C filters approximate the desktop FunDSP filters. This is not a claim of sound parity or hardware acceptance. See [status](docs/STATUS.md), [controls](docs/CONTROLS.md) and [installation](docs/INSTALL.md).

## Granulator and G8

Press FX, then Right for G8, Right again for Granulator and once more for
Grain Bus. Shift + FX jumps directly to G8. See [device controls](docs/CONTROLS.md#devices).
Factory sounds load with both devices bypassed. To audition a cloud, enable
Granulator with K1, play a long note, then turn K8 on to freeze the capture.
Use K2 for dry/wet and K5 to transpose the grains independently of the synth.

User sounds include both devices, the gate pattern and its routing. Browser
projects also retain the grain budget. The rolling audio itself is temporary.
Back up user banks first. This build reads earlier user sounds, but older
firmware cannot read patches saved with the new device settings.

## Build

Use Linux/WSL with Python 3, a C compiler, Node.js, Zig 0.13.0 and the JieLi pi32v2 Linux toolchain. Compiler binaries and official stock firmware are external prerequisites; all source dependencies are included here.

```sh
python3 tools/build.py test
ZIG=/path/to/zig python3 tools/build.py wasm
JIELI_TOOLCHAIN=/path/to/toolchain python3 tools/build.py smk
node tools/package.mjs --stock '/path/to/SMK-37 Pro_016.fwsc'
```

From this directory, `python -m http.server 8798 --bind 127.0.0.1` serves the simulator at http://127.0.0.1:8798/web/ and updater at http://127.0.0.1:8798/web/update.html. Click Enable audio in the simulator. The parent launcher's `/monomi/` route uses the same files.

GPL-3.0-only; retain [attribution](LICENSING.md). MonoMI has its own local Git repository on `main`; see [repository boundaries](docs/REPOSITORY.md) for publication and parent integration. Build outputs and stock inputs are ignored.

## Patch banks and saving

PATCH (or Home Pad 9) opens the selected bank without changing sound. Pad 1 loads, Pad 2 returns Home, Pad 3 saves, and Pad 4 selects a bank. On the bank screen, Pads 1–4 select Factory 1–4 and Pads 9–12 select User 1–4. Each bank has 16 patches. Left/Right or K1 moves within that bank and stops at its first/last patch. Pad 1 or PARA confirms a load/save; Pad 2 or Left cancels.

Factory banks are read-only: Save from a factory bank opens user-bank selection. Choose a user bank, choose a destination patch, then press Pad 3 and confirm. Factory 1 preserves the original sixteen sounds. Factory 2 is Industrial, Factory 3 Ambient, and Factory 4 Techno/Trance. Each genre sound has a distinct 128-step/eight-bar phrase and tempo. Confirming a genre load replaces sound, FX, sequence and tempo; it keeps playback running or stopped as it was. Bank 1 loads retain the existing sequence and tempo. See [the catalog](docs/FACTORY_BANKS.md) for names and tempos.

User patches store sound parameters, all seven FX settings and randomization masks. User sound loading preserves sequencer notes, tempo, transport, master level and performance gates. Storage failure or an empty/corrupt patch leaves the current sound unchanged. A save is reported successful only after storage commits.

Browser user banks use engine-specific IndexedDB and remain separate from device banks. Export project still saves the complete browser project, including its sequence. Normal Save cannot erase another instrument’s bank.

## Release version

Run `npm run version:sync` to increment the patch version or
`npm run version:sync -- X.Y.Z` to set a specific version. The command
updates package.json, the README badge and, inside the TLBX-1 workspace,
the expected docs release version. Run `npm run version:sync -- --check`
to check these values without changing them.

The hardware and WASM builds read package.json for **GLOBE → About**.
Rebuild both after a version change, then package the firmware and refresh
the docs snapshot. The hosted installer checks the downloaded version.
Use matching `release/X.Y.Z` and `vX.Y.Z` refs for release builds.
