# Install MonoMI

## Candidate 2026-12-16: BUILD 3, USB MIDI to the computer

USB-MIDI moves from endpoint 1 to bulk endpoint 4 (0x84 / 0x04), the layout M-VAVE's
stock firmware uses: on endpoint 1 nothing the keyboard sent ever reached the
computer (see
[Animate USB MIDI investigation](https://github.com/MMI-Studios/tlbx1-animate-smk37/blob/9dffe1b176f1a22e2e00da14377b0fd5c2a80dfe/docs/USB_MIDI_OUT_INVESTIGATION.md)).
Same `usb.c` change as SynDRM BUILD 8, which passed the owner's hardware check (MIDI into
a DAW, Connect and check, saved-data backup and restore, with USB audio on). USB audio
stays on endpoints 2 and 3; bcdDevice 3.07. The RAM updater is unchanged
(`smk37-loader.bin` `5c38b272…`). This updater page also accepts a keyboard running
SynDRM now. About → BUILD 3. Reproducible; all tests pass. Not yet tested on hardware.

| File | SHA-256 |
| --- | --- |
| `monomi-candidate.bin` (116,080 bytes) | `fae86ac3fc67bb6b831ef14df7efea1db5e4368ce6b55da8c07f31664723acc0` |
| `monomi-update.bin` | `f0e302507a1e1f1437bf6fae7c22e74c30f824792d99e538af4b507a30063632` |
| `MonoMI-SMK-37-Pro_985.fwsc` | `a8d3e77b3803621ee8cf6ada518f83dce9122c594f0a6467fe9772359759d005` |
| `MonoMI-SMK-37_985.fwsc` | `ce4cc57e154418532ed2aca0a81b8b86ca2ac2d63eb6a5265edacfb91fe76956` |

## Candidate 2026-12-09e: About page "BUILD 1" and website

About page: build number on its own line below the version (BUILD 1), website
**tlbx.mmistudios.io**. Supersedes 2026-12-09d. Reproducible; tests pass. Not
tested on hardware.

| File | SHA-256 |
| --- | --- |
| `monomi-candidate.bin` (75424 bytes) | `7b4ba5eb826ef9ffe8573e69aa9e567ad34e828ba8135e360211df13d8d2ffbb` |
| `monomi-update.bin` | `b712acaab427187de2c343ce9c0f7fbc24916b52fd53a5abead25354ef0370bb` |
| `MonoMI-SMK-37-Pro_985.fwsc` | `2877e9dbe7537abc5a1dbce8590febd8d566970c5fe4052173cbf25277919949` |
| `MonoMI-SMK-37_985.fwsc` | `2670542164f18e7ab3c90c86bd4496f19dc5892462895238c680bbe8db995c8b` |

## Candidate 2026-12-09d: Global About page

Global gains a read-only **About** page just before Overload (Overload stays Left
once from Audio; About is Left twice): name, version, firmware ID, MMI Studios /
Richard Bakos, Melodee credits, GPL-3.0, tlbx.mmistudios.io. Includes every
earlier change. Reproducible; tests pass (About drawn within the command budget).
Not tested on hardware.

| File | SHA-256 |
| --- | --- |
| `monomi-candidate.bin` (75408 bytes) | `20077ddf8a548c3a9ab75b9d798a5451260c9b8c39c3288f9f4cf778fd947595` |
| `monomi-update.bin` | `b60cdcd84901eef5cf542f66b1580080904d5e2200b359c87c5ff2e56ab55ff8` |
| `MonoMI-SMK-37-Pro_985.fwsc` | `a4cb2a98f47a6d3b549caf7ae88c058f3b575a036b93034705e204d571f3bbc0` |
| `MonoMI-SMK-37_985.fwsc` | `c31611ba2eefa54fb236a452549451ee91c3c73fe4e1fbb1fc33e6c633f9fa0d` |

## Candidate 2026-12-09c: USB names "TLBX-1 MonoMI SMK37"

Windows, DAWs and the updater now show **TLBX-1 MonoMI SMK37** (audio: **TLBX-1 MonoMI SMK37 Out** /
**In**; updater mode: **TLBX-1 MonoMI SMK37 Update**), manufacturer **MMI Studios**,
instead of Melodee. USB IDs unchanged (shared by all four firmwares), so remove
old Melodee / other TLBX-1 entries in Device Manager if Windows keeps an old
name. The updater accepts all four TLBX-1 names, Melodee and SMK-37.
Includes the MIDI page. Reproducible; tests pass. Not tested on hardware.

| File | SHA-256 |
| --- | --- |
| `monomi-candidate.bin` (75168 bytes) | `19fc29d9147cbfc5e15eab92722accaac81e6829582b319682ca0882f72521bb` |
| `monomi-update.bin` | `fa6b523db7dbbe8a5a7a5af2f63b9abd149bfab6f36ffa1ca71e397c4539d10c` |
| `MonoMI-SMK-37-Pro_985.fwsc` | `bc95e9f9d1f342bea76cde179362a69f56f25ba53d5e49eb6ba1d94c1ae24010` |
| `MonoMI-SMK-37_985.fwsc` | `839b7ca8f556912458b6d90c61938d1c04f7135b32ecc3ab5349cd47990de8cf` |

## Candidate 2026-12-09: MIDI page (channel, clock, transport) and USB MIDI out

Ported from Animate BUILD 5 (hardware-confirmed there): Global **MIDI** page with
MIDI CHANNEL, MIDI CLOCK (INT / MIDI IN) and TRANSPORT (OFF / ON); incoming USB
clock steps the sequencer and sets TEMPO; Start / Continue / Stop drive it. Keys,
wheels and sustain are queued as USB MIDI out (still not received by hosts; open
USB issue). Settings not saved. Reproducible; native tests pass incl. a sync
test. Not tested on hardware.

| File | SHA-256 |
| --- | --- |
| `monomi-candidate.bin` (75072 bytes) | `90f9ff7915bcd858766b7480babc9a89099177a59fb793c508e692d099bd0581` |
| `monomi-update.bin` | `811ee8719aecd2289d957167a56b5df16fa02516577a2f9bba9894335ed04de1` |
| `MonoMI-SMK-37-Pro_985.fwsc` | `6be6625d456e4fba09affcb5fbfa340dbdfdca6b3cb15e4eca64c6ef4be82d16` |
| `MonoMI-SMK-37_985.fwsc` | `f7659fb8af62df860e7720d59e4824a797c9d65525cfd31a6045060b280fa5b6` |

The 2026-12-04 candidate passed offline packaging; hardware acceptance remains
outstanding. Browser package SHA-256:
`6d9c5757817d69dd6e56e906db2eddb7edd829570ece76853560ad13de9953ff`.
Shared host: http://127.0.0.1:8797/monomi/update.html.

Build/package first; check HANDOFF.md for whether a verified candidate exists.
Use `build/smk/monomi-update.bin` with this firmware's browser updater, never
`monomi-candidate.bin` (raw application). Packaging requires an unchanged,
user-supplied official SMK-37 Pro V016 file; see assets/stock/README.md.

1. Export any browser project and save work on the currently installed synth.
2. Start the local server described in README.md and open `/web/update.html`.
3. Select the packaged `monomi-update.bin`; let its hash/format checks complete.
4. Connect the SMK; close competing MIDI clients and use one browser window only.
5. Tick the saved-state confirmation and click **Start device updater** (grant
   Web MIDI/SysEx access). The page finds the SMK output (Melodee,
   TLBX-1 Animate SMK37 or SMK-37) itself, switches to the built-in updater
   (sound stops) and waits for its identity; several outputs → choose under
   **Other options**, where **Connect and check** (diagnostic) also remains.
   Then click **Install / resume MonoMI 985**.
6. Keep power/USB connected through programming, readback and restart.
7. Start the physical output at a low listening level; audition a dry note,
   held-key fallback, envelopes and filters before enabling FX.

The updater reports transfer, verification and restart separately. A missing
identity reply does not prove the device was not programmed; inspect its screen
and retain the log before retrying. Existing Animate/Void/FMMI updaters remain
the paths back to their respective firmware packages.
