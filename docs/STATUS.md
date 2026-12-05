# MonoMI implementation scope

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
arrangements, device saving, scale/chord mapping, arp, TRS MIDI or variable
sample format are implemented. Browser projects are supported separately.

Audio runs on CPU0; the proven board's worker/USB/scanner infrastructure is
retained but this monophonic DSP does not submit CPU1 jobs. There is no overload
voice shedding. Conservative fixed synth attenuation and the inherited final
FX bounds remain; physical loudness and worst-case timing require hardware checks.

See HANDOFF.md for actual validation and current packaging results. Do not
infer a successful flash or hardware acceptance from a successful build.
