# MonoMI firmware instructions

Read README.md, HANDOFF.md, docs/STATUS.md and docs/CONTROLS.md before work.
Use apply_patch for edits. Required source dependencies stay local; do not bundle
stock firmware or introduce dependencies on sibling project sources.
The owner authorized MonoMI tests, simulator/SMK builds and offline packaging
on 2026-12-04. Git operations, publication and flashing are not authorized.
Preserve the shared control contract: navigation, FX and LED meanings are not
engine-specific. Sequencer edits apply during playback. Keep hot code/tables in
SRAM, use bounded allocation-free DSP, and do not add automatic voice shedding.
Document approximations and actual validation; compilation is not hardware acceptance.
