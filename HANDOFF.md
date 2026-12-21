# MonoMI handoff — 2026-12-17 devices

## 2026-12-19 bug fixes

Use the updated local updater with the matching firmware for two-pass restore.
Storage recovery, MIDI reconnect handling and G8 bypass changed. Local storage,
simulated restore, WASM and SMK builds and offline packaging passed. Hardware
checks remain open. Back up saves and export user audio separately before
testing migration and reconnect on a spare keyboard.

## Audio (2026-12-18)

The grain renderer now tracks active slots and caches pan gains. Check live budget changes and dense playback on hardware.
Native, storage, WASM device checks and SMK build passed. Packaging pending.

## Vectorscope (2026-12-18)

The display now uses up to 16× automatic vectorscope zoom.
Native display checks and WASM and SMK builds passed. Verify quiet and
loud patches on the keyboard next. Updater packages have not been refreshed.

Granulator and G8 are integrated in the standalone runtime and simulator.
See docs/CONTROLS.md and docs/STATUS.md. The offline update starts with
SHA-256 e9eba4d5. The owner confirmed the device controls and global
settings on hardware. Next check high-density timing and user patch recall.

## 2026-12-09 About BUILD 1

## Firmware release automation (2026-12-13)

Added release branch PR builds and tag-matched GitHub Release uploads.
Local SMK builds and offline packaging passed. Workflow YAML and portable
hashes checked locally. Configure SMK37_V016_URL and verify the first hosted
run. No releases published or hardware flashed.

## Patch storage (2026-12-12)

Saves now abort on flash read errors during either A/B selection. Native
bank tests passed with faults at every read before erase. Rebuild and review
packages before device testing. No hardware was flashed.

## Genre factory banks (2026-12-10)

Bank 1 remains the original sixteen sounds. Banks 2–4 now contain 48 Industrial,
Ambient and Techno/Trance recipes with individual 128-step phrases. Confirmed
genre loads replace sound, FX, sequence and tempo, preserving transport state;
Bank 1 and user loads preserve sequence/tempo. Browsing is nondestructive.
Genre/slot keys and BPM match the other firmwares. See docs/FACTORY_BANKS.md
(FACTORY_BANKS.md from this directory) for the musical catalog.

Native runtime/storage, WASM/worklet and all 48 full eight-bar sequence-only
audio checks passed, including distinct patterns/sounds, key/BPM, populated
pages, finite bounded output and no automatic playback. SMK build and offline
packaging passed: application 116072 bytes; portable SHA-256
a2214fa2954b65bc768ef934a566a6ae93950bf4c79970d6f554754ddff9fae9.
No flash layout or DSP change. Hardware audition remains outstanding; no
flashing, deployment or Git actions. Next: audition the genre sequences.

## Four factory/user banks (2026-12-10)

Implemented 64 factory sounds and 64 user slots, shared PATCH controls and
engine-specific browser/device persistence. User payload is compact and validated
before application; user loading preserves sequence/transport. Factory loads retain
their existing sequence behavior with an explicit confirmation warning. Hardware
storage uses grouped A/B replacement and ownership checks; browser IndexedDB writes
are acknowledged only after transaction commit. Device setup backs up before explicit
initialization when the namespace is not blank.

Validated native runtime plus all64 factory loads and all64 user round-trips,
invalid payload/stale acknowledgement/failed save handling, sequence preservation,
storage interruption/ownership tests, WASM build and worklet tests. Root browser
validation in Chromium passed all3 instruments: edit parameter, save User4 Patch16,
reload, load exact value, with no page errors in isolated browser contexts.
SMK compilation and offline packaging passed. Current local package identities and
hashes are recorded in build/smk/package-report.json. No hardware flashing or
physical persistence/manual sound audition was performed. Next: owner auditions
new presets and verifies save/reboot/load on hardware.


About page: "BUILD 1" on its own line below the version; website
tlbx.mmistudios.io. Raw 7b4ba5eb… (75424 bytes), portable b712acaa…;
reproducible; tests pass. No flashing, no Git.

# MonoMI handoff — 2026-12-09 About page

Global gains a read-only About page (page 5 of 6; Overload stays last): name,
version, ID SMK-37_985, MMI Studios / Richard Bakos, Melodee credits, GPL-3.0,
tlbx.mmistudios.io. Raw 20077ddf… (75408 bytes), portable b60cdcd8…;
reproducible; tests pass. Not hardware-tested. No flashing, no Git.

# MonoMI handoff — 2026-12-09 USB names

USB strings now "TLBX-1 MonoMI SMK37" (+ Out / In / Update), manufacturer MMI
Studios, via the Animate pattern: vendor usb.c USB_STRINGS_OVERRIDE hook,
tools/build.py generates gen/smk37_usb_strings.h. Updater regexes accept all four
TLBX-1 names; cache query ?v=names2. Raw 19fc29d9… (75168 bytes), portable
fa6b523d…; reproducible; tests pass. Not hardware-tested. No flashing, no Git.

# MonoMI handoff — 2026-12-09 MIDI page

Owner request (from the Animate session): ported Animate BUILD 5's MIDI features.
src/runtime.c: Global MIDI page (page 4; Overload now page 5) with MIDI CHANNEL,
MIDI CLOCK (INT / MIDI IN: 6 ticks per sixteenth, tempo measured per beat) and
TRANSPORT (Start / Continue / Stop), not saved; af_midi routes 0xF8+ to
realtime(). src/hardware_entry.c: keys / wheels / sustain queued as USB MIDI out
on the channel (hosts do not yet receive it: open USB issue). Native tests pass
incl. sync test; SMK raw 90f9ff79… (75072 bytes), portable 811ee871…;
reproducible. Not hardware-tested. No flashing, no Git.

# MonoMI handoff — 2026-12-07 updater route

Owner request (applied from the Animate session): the browser updater now uses
the device-updater-first route shared by Animate/Void/FMMI. Copied Animate's
web/loader-entry.js (startDeviceUpdater, smkOutputs), web/discovery.js and
vendor/melodee/web/installer fm1ota.js / smk37-update.js (accept TLBX-1 Animate
SMK37, Melodee and SMK-37 names; raw MIDI logging only with ?rawlog);
update.html/update.js re-laid out (Connect and check under Other options).
Added tests/loader_entry_test.mjs and tests/discovery_test.mjs (pass). No
firmware source change, no rebuild/package needed, no flashing, no Git.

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
