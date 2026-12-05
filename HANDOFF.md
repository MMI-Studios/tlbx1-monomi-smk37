# MonoMI handoff — 2026-12-04

## Local repository initialization

Owner requested the same repository treatment as the other engines. Initialized
an independent local Git repository on main. Existing .gitattributes and
.gitignore retained; checked that generated builds, WASM, updater manifests and
stock inputs are ignored, while the parent does not ignore this directory.
Added docs/REPOSITORY.md and corrected README's pre-initialization wording.
No staging, commits, remotes, pushes, builds/tests or device operations in this
repository-setup task. Initial commit, remote and parent submodule registration
remain owner-controlled next steps. Existing source dependencies are local.

New standalone adaptation requested by owner. Authorized focused regression
checks, simulator/SMK builds and offline packaging; no flashing or Git operations.
Implemented source is under this directory with local platform/display/FX
dependencies. See docs/STATUS.md for departures from desktop behavior.

## Validation completed

Native regressions passed: startup silence, held notes, Hold release, audible
C/G/C last-note fallback, parameter endpoints/NaN rejection, bounded output,
eight sounding presets, live step editing, envelope selection and display bounds.
Inherited flash/profile/updater regression checks passed. WASM worklet checks
passed finite nonzero audio, complete project roundtrip, malformed-import
preservation and display command bounds. Default test-note peak was 0.022644 FS;
this is not a physical loudness measurement or an all-preset peak claim.

SMK and WASM builds passed using the existing external Zig/JieLi toolchains.
SMK raw image is 73,536 bytes; linker checks passed for hot-path SRAM placement,
flash/RAM bounds and the retained 189,760-byte resource arena. Mono DSP uses CPU0;
the worker infrastructure remains idle, not a claim of parallel synthesis.

Offline packaging passed official-input/hash/protected-range checks, and the
browser package parser accepted the served manifest/hash without MIDI access.
Stock V016 was read through an explicit --stock path from the existing local
Animate assets; it was not copied into this project or made a source dependency.

| Artifact | SHA-256 |
|---|---|
| monomi-candidate.bin | 52e00ce5bf73c8ba6c0963d1cf63f1afd36aa3b836631fc23779704ff424cdc8 |
| monomi-update.bin | 6d9c5757817d69dd6e56e906db2eddb7edd829570ece76853560ad13de9953ff |
| MonoMI-SMK-37-Pro_985.fwsc | c9dc0a38eb1cf9a3ca9f58601dea0f9aa1210cf70315c97e7183daa8e4878c8d |
| MonoMI-SMK-37_985.fwsc | 9d34961f2b1f9bbefde3150f944cdd1f357697d85dff495b1b923ce8be08a3c9 |

## Local host and remaining checks

Parent launcher serves http://127.0.0.1:8797/monomi/ and redirects
/monomi/update.html to /monomi/web/update.html so the updater's local vendor
modules resolve inside this project. Verified HTTP 200 for simulator, WASM,
loader chooser, updater modules and existing Animate/Void/FMMI simulator pages.
Restarted only the identified shared launcher processes; port 8795 left alone.
agent-browser CLI and CUA browser host were unavailable. No interactive browser
or visual acceptance is claimed. No device writes or Git operations occurred.

Next: audition the simulator, then a deliberate hardware test of dry sound,
filters, note fallback, envelope/FX edits, tactile navigation and timing with
all three LFOs/effects enabled. Desktop filter parity, hardware audio/timing,
and interactive browser playback remain unverified. Device saving, recording,
step locks, arp/scale/chord modes are explicitly outside this baseline.
