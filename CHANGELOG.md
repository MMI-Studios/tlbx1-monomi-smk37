# Changelog

User-visible changes for the standalone MonoMI firmware for SMK-37 Pro. Consolidated from the implementation and project records on 2026-12-09; no unrecorded release dates are assigned. SMK-37_985 is the update identity.

## [0.3.1] - 2026-12-19

- Added a two-pass restore that checks the backup before writing, verifies each sector and commits bank ownership last. Retry an interrupted restore with the updated updater and matching firmware.
- Protected legacy saves during setup. The updater now saves persistent audio with the running instrument’s patches and settings. Complete restores reproduce every audio slot. Older patch-only backups leave audio unchanged.
- Improved USB MIDI recovery and updater port selection during reconnects.
- Fixed G8 smoothing so bypass returns to unity gain.

## [0.3.0] - 2026-12-19

- Added USB MIDI access to read, replace and clear individual user patches from the Library Manager.
- Added shared SMK-37 storage and verified backup and restore in the updater. Compatible updates keep saves. Confirming an instrument switch erases the previous banks and settings. Back up each instrument before switching.
- Skipped inactive grain slots and calculated stereo gains once per grain. Existing grains finish naturally when the budget is reduced.
- Added automatic vectorscope zoom up to 16× for quiet signals while preserving stereo balance and audio levels.
- Added `npm run version:sync` for package.json, the README badge and the hosted release version. Hardware and simulator About screens, installer metadata and release assets now use the package version.

## [0.2.0] - 2026-12-16

- Added a live stereo Granulator with freeze, pitch, reverse, feedback, spray, timing and size variation, dry/wet mix and selectable 8/12/16/24 grain budgets.
- Added G8 with 64 adjustable gate levels, five synchronized rates, smoothing, live pad editing and PRE/POST FX routing. Factory sounds include editable patterns with both devices bypassed.
- Saved both devices with user sounds and browser projects. Older sounds load with the devices bypassed. Earlier firmware cannot load newly saved sounds.
- Recognized Tape-Deck SMK37 application and updater ports in MonoMI MIDI discovery and automatic selection.
- The browser updater now stops if another updater conflicts with the selected keyboard. During the switch to update mode, it checks that the selected output disconnects, other keyboards stay connected and only one matching updater appears. Before installation, it rechecks the device identity and requires both MIDI ports to remain connected with matching IDs.
- When resuming an update, the browser rechecks the MIDI ports after the keyboard replies. It stops if another SMK appears or an original updater port changes.
- **Connect and check** now explains when it clears a verified connection and how to enable installation again with **Start device updater**.

## [0.1.2] - 2026-12-16

- Moved USB MIDI streaming to endpoint 4 to correct outbound MIDI transmission and identity responses.
- Preserved USB audio support and the existing RAM-based updater.
- Added SynDRM recognition throughout MIDI discovery, updater entry and installation.
- Refreshed browser module versioning to ensure updated device detection logic loads.
- Expanded loader regression coverage for cross-firmware compatibility.
- Updated the About screen to BUILD 3 and refreshed installation documentation and firmware package references.

## [0.1.1] - 2026-12-11

- Added four factory and four user banks, each with 16 patches. Kept Bank 1 intact and organized Banks 2–4 as Industrial, Ambient and Techno/Trance. Each genre sound includes its own eight-bar sequence and FX, with matching per-slot tempo/key across the four firmware engines.
- Added confirmed factory sequence/tempo replacement for genre sounds while retaining transport state. Bank 1 and user sound loads preserve the sequence.
- Added PATCH Pad 4 bank selection: Pads 1–4 select factory banks and Pads 9–12 select user banks. Left/Right and K1 stay within the selected 16-patch bank.
- Added confirmed user sound Save/Load on hardware and in separate browser-local banks. Sound parameters, FX and masks are saved without replacing sequencer data. Factory banks stay read-only; Save directs users to a user bank.
- Added guarded device-storage setup with backup and explicit initialization for nonblank storage; normal Save does not erase unowned data. Save status follows durable commit, and failed/corrupt loads preserve the current sound. A failed read of either storage copy now stops the save before erasing any patches.

## [0.1.0] - 2026-12-09

### Instrument

- Adapted desktop MonoMI as one monophonic three-oscillator instrument with sine/triangle/saw/pulse waves, enable, octave, detune, mix and PWM controls.
- Added two filters with five modes, bypass, cutoff/resonance, morph, drive, serial/parallel routing and envelope-driven saturation.
- Added amp and two filter ADSRs with shared/independent envelope routing, plus three LFOs with fifteen targets, five shapes and tempo synchronization.
- Added last-note priority with held-key fallback, MIDI input, Hold, sustain, pitch bend and mod-wheel control of LFO 1 depth.
- Added one live-editable 128-step sequence across eight pages, per-parameter randomization masks and eight factory sounds.
- Used bounded, allocation-free DSP with block-rate coefficient/modulation preparation. Monophonic synthesis runs on CPU0 without automatic voice shedding.

### Interface and effects

- Adopted shared Home/PARA/FX/GLOBE navigation, Shift shortcuts, physical LED meanings, guarded preset loading and scope/spectrum/vectorscope views.
- Added dedicated oscillator/filter banks and direct LFO/envelope selection; faders edit the selected amp/filter ADSR, with cubic attack/release response.
- Added coarse/fine knob adjustment, including 0.1 Hz LFO rate steps and Shift-held 0.01 Hz steps.
- Added distortion, chorus, delay/reverb, level, pan and glide controls.
- Added a hardware-layout simulator and browser project import/export preserving parameters, steps, masks, tempo, Hold, master and effects.

### MIDI and installation

- Added Global MIDI channel selection, internal/external clock and optional Start/Continue/Stop following. External clock advances sixteenth steps every six ticks and measures tempo per beat. Settings reset at power-on.
- Added outgoing key/wheel/sustain MIDI queuing; host reception remains unresolved.
- Renamed USB strings to MMI Studios / TLBX-1 MonoMI SMK37 with audio/updater suffixes. Updaters recognize all four TLBX-1 names and legacy SMK/Melodee names.
- Made device-updater entry the default browser installation route after package verification and saved-work confirmation. Retained direct identity probing under Other options and opt-in raw MIDI logging with `?rawlog`.
- Added an independent source repository with local platform dependencies, simulator/build tools and dedicated portable/official-updater packaging. Official stock V016 remains user-supplied rather than distributed.

### Known limitations

- USB MIDI output and running-firmware identity replies remain unresolved; the default updater route does not repair the underlying USB-output issue.
- Embedded filters approximate the desktop FunDSP filters; exact sound parity is not claimed. MonoMI remains monophonic.
- No device saving, recording, step locks, arrangements, scale/chord mapping, arpeggiator, TRS MIDI or selectable sample format.
- Recent MIDI/USB-name changes have not received recorded hardware acceptance.
