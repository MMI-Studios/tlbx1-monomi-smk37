# MonoMI controls

Common navigation and physical LEDs follow Animate, Void Seed and FMMI.

| Control | Action |
|---|---|
| Shift + GLOBE | Home |
| Home pads 1–3 | Oscillator 1–3 controls |
| PARA, Left/Right | Seven sound banks: O1, O2, O3, Filter 1, Filter 2, routing, output |
| Shift + PARA / Shift + Pad 8 | LFOs; arrows or pads 1–3 select LFO |
| Shift + Pad 5 | Cycle Amp → Filter 1 → Filter 2 envelope and show it |
| Envelope page pads 1–3 / arrows | Choose envelope |
| Faders 1–4 in Sound/Envelope | Selected envelope Attack, Decay, Sustain, Release |
| FX | Distortion, chorus, delay, reverb, level, pan, glide on K1–K7 |
| Shift + Pad 4 | Mixer: K1 level, K2 pan, F1 level |
| Shift + Pad 6 | Randomization masks; arrows page through every parameter |
| Shift + ARP | Randomize enabled parameters |
| Shift + REPEAT | Latched Hold |
| SEQ / Shift + Pad 2 | Sequencer; arrows choose one of eight pages |
| Sequence pad | Toggle step; hold pad and turn K1 to change note |
| PLAY | Start/stop transport without leaving the editor |
| PATCH | Browse eight sounds; Pad 1/PATCH asks to load; Pad 1/PARA confirms; Pad 2/Left cancels |
| GLOBE | Audio, Timing, Engine, MIDI, About, Overload pages (Left once: Overload, twice: About, three times: MIDI) |
| Shift + Pad 16 | Visualizer; arrows select scope/spectrum/vectorscope |

Pitch wheel bends two semitones. Mod wheel sets LFO 1 depth. Last pressed key
wins; releasing it returns to the most recently pressed key still held.
The instrument has one monophonic voice, not a configurable polyphonic pool.

Knobs normally traverse continuous ranges in about 100 steps; Shift provides
fine adjustment. LFO rate uses 0.1 Hz normally and 0.01 Hz with Shift.
ADSR values use desktop step units (one unit = 15/tempo seconds); sustain is
0–128. Attack/release faders use a cubic response. The current envelope is named
below Sound/Envelope controls. Faders are inactive outside Sound/Envelope/Mixer.

Oscillator wave: 0 sine, 1 triangle, 2 saw, 3 pulse. Octave: 0 normal, 1 down one,
2 down two. Filter modes: 0 ladder/highpass morph, 1 low/highpass morph,
2 highpass, 3 ladder lowpass, 4 bandpass. ENV TARGET: 0 Filter 1, 1 Filter 2,
2 both; independent envelopes override that shared target.
LFO targets 0–14: cutoff, resonance, morph, filter-envelope amount/polarity,
glide, O1–3 detune, O1–3 mix, O1–3 PWM. Shapes: sine, triangle, saw, square,
sample-and-hold. Sync frequency = tempo/(15 × steps).

Preset loading replaces sound and FX and releases notes; it retains the sequence.
Browser exports save parameters, sequence, masks, tempo, Hold, master and FX.
Device saving, recording, arpeggiation and scale/chord functions are unavailable;
their buttons are not reassigned to unrelated operations.

## MIDI page (Global)

K1 **MIDI CHANNEL** 1–16 (send channel for keys, wheels and sustain; default 1),
K2 **MIDI CLOCK** INT / MIDI IN, K3 **TRANSPORT** OFF / ON. MIDI IN: the
sequencer steps every 6 incoming clock ticks (sixteenths) and TEMPO follows the
measured beat; with no clock, a playing sequence waits. TRANSPORT ON: MIDI Start
restarts from step 1 (on the next tick with MIDI clock), Continue resumes, Stop
stops. Same behaviour as Animate. Not saved: 1 / INT / OFF at power-on. In FL
Studio enable the keyboard's MIDI output and Send master sync. Keyboard ->
computer MIDI is sent but does not yet arrive (open USB issue, see
animate-firmware/docs/USB_MIDI_OUT_INVESTIGATION.md).

## About page (Global)

Read-only: TLBX-1 MonoMI, version, build number, firmware ID SMK-37_985, MMI Studios / Richard
Bakos, credits (based on Melodee by Leo Kuroshita; SMK port by ChanceTheMaker),
license GPL-3.0, tlbx.mmistudios.io.
