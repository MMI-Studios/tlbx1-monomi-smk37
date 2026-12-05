# Install MonoMI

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
4. Connect the SMK and grant Web MIDI/SysEx access. Close competing MIDI clients.
5. Inspect the detected identity and package, then explicitly start installation.
6. Keep power/USB connected through programming, readback and restart.
7. Start the physical output at a low listening level; audition a dry note,
   held-key fallback, envelopes and filters before enabling FX.

The updater reports transfer, verification and restart separately. A missing
identity reply does not prove the device was not programmed; inspect its screen
and retain the log before retrying. Existing Animate/Void/FMMI updaters remain
the paths back to their respective firmware packages.
