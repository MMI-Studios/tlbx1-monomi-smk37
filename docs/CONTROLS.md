# MonoMI controls

## Devices

Press FX to return to the original effects. Left and Right cycle between
Effects, G8, Granulator and Grain Bus. Device edits are live during playback.

| Page | Controls |
|---|---|
| GLOBE → Audio | K3 grain budget (8, 12, 16 or 24, default 12), K4 G8 position (PRE or POST FX) |
| G8 (Shift + FX) | K1 enable, K2 gate steps per sixteenth (1, 2, 4, 8, 16), K3 smoothing (0–100 ms), K4 select step, K5 amplitude (0–15), K6 page |
| G8 pads | Toggle the selected page’s 16 steps. Shift + arrows also changes page. K4 selects a step without toggling it. |
| Granulator | K1 enable, K2 dry/wet, K3 rate (1–64 Hz), K4 size (8–450 ms), K5 pitch (±36 semitones), K6 contour, K7 spray, K8 freeze |
| Grain Bus | K1 timing jitter, K2 size variation, K3 stereo width, K4 feedback, K5 read position (0 is newest), K6 reverse |

MonoMI captures about 372 ms of mono synth output and returns stereo grains.
Freeze holds that buffer. When recalled on an empty buffer, it captures the
first loop of new sound. Bypassing the Granulator clears the capture.
Full wet keeps feeding the buffer. Reducing the budget lets active grains finish.
G8 gates the blend before FX in PRE, or the complete mix in POST. Delay
and reverb continue internally while POST is closed. Both devices start
bypassed on older sounds. The sequence edits notes, not device automation.

## Instrument controls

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
| PATCH | Browse the current 16-patch bank; Pad 1/PATCH loads, Pad 2 Home, Pad 3 Save, Pad 4 Banks; Pad 1/PARA confirms; Pad 2/Left cancels |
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

Preset loading replaces sound and FX and releases notes. Banks 2–4 also load
their sequence and tempo; Bank 1 and user sounds retain the current sequence.
Browser exports save parameters, sequence, masks, tempo, Hold, master and FX.
Recording, arpeggiation and scale/chord functions are unavailable;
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


## Patch banks and saving

PATCH (or Home Pad 9) opens the selected bank without changing sound. Pad 1
loads, Pad 2 returns Home, Pad 3 saves, and Pad 4 selects a bank. On the bank
screen, Pads 1–4 select Factory 1–4 and Pads 9–12 select User 1–4. Each bank has
16 patches. Left/Right or K1 moves within that bank and stops at its first/last
patch. Pad 1 or PARA confirms a load/save; Pad 2 or Left cancels.

Factory banks are read-only: Save from a factory bank opens user-bank selection.
Choose a user bank, choose a destination patch, then press Pad 3 and confirm.
Factory 1 preserves the original sixteen sounds. Factory 2 is Industrial,
Factory 3 Ambient, and Factory 4 Techno/Trance. Each genre sound has a distinct
128-step/eight-bar phrase and tempo. Confirming a genre load replaces sound,
FX, sequence and tempo; it keeps playback running or stopped as it was.
Bank 1 loads retain the existing sequence and tempo. See [the catalog](FACTORY_BANKS.md) for names and tempos.

User patches store sound parameters, all seven FX settings and randomization
masks. User sound loading
preserves sequencer notes, tempo, transport, master level and performance gates.
Storage failure or an empty/corrupt patch leaves the current sound unchanged.
A save is reported successful only after storage commits.

Browser user banks use engine-specific IndexedDB and remain separate from device
banks. Export project still saves the complete browser project, including its
sequence. Device storage is isolated by firmware; switching firmware does not
share user patches between engines. If an existing device region is not blank,
use [Device storage setup](../web/provision.html) to back it up and explicitly
initialize this firmware's storage. Normal Save never silently erases foreign data.
