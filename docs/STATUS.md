# MonoMI implementation scope

## Granulator and G8 (2026-12-17)

MonoMI now feeds a 16,384-sample mono ring with a stereo granular return
and selectable pre/post G8. The Granulator uses linear interpolation and
trapezoidal windows. There is no tape player or device automation. Patch
size increased from 376 to 426 bytes within the 440-byte slot. The storage
layout is unchanged. Native, storage, WASM worklet, device and 48 genre
renders passed. Run node tests/devices_test.mjs after the WASM build.
SMK image 121,440 bytes, resource arena 156,992 bytes. Offline packaging
passed. The owner confirmed the physical Granulator, Grain Bus and G8
controls, grain budget selection and PRE/POST routing. High-overlap timing
and hardware save and recall remain unverified.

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


The desktop references are `crates/tlbx1-engines/src/monomi.rs`,
`monomi_extras.rs` and the waveform/envelope helpers in `tlbx1-audio-core`.
They are references, not build dependencies on the private parent repository.

The port retains the oscillator controls, dual-filter routing, three envelopes,
three LFOs and fifteen target meanings. Coefficients/modulation update every
32 samples; oscillator phases and envelopes update per sample. Interpolated
sine/tanh tables and a bounded exponential approximation replace library math.
Stable embedded state-variable/ladder filters replace FunDSP units: exact
desktop filter response and sound parity are not established.

One mono instrument uses last-note priority and held-key fallback. Host key
release replaces timed desktop keyboard gates; sequencing uses one 128-step
lane, fixed sixteenth-note division and 50% gate. No step locks, recording,
arrangements, scale/chord mapping, arp, TRS MIDI or variable
sample format are implemented. Browser projects are supported separately.

Audio runs on CPU0; the proven board's worker/USB/scanner infrastructure is
retained but this monophonic DSP does not submit CPU1 jobs. There is no overload
voice shedding. Conservative fixed synth attenuation and the inherited final
FX bounds remain; physical loudness and worst-case timing require hardware checks.

See HANDOFF.md for actual validation and current packaging results. Do not
infer a successful flash or hardware acceptance from a successful build.
