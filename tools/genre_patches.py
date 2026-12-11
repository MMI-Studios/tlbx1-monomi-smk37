#!/usr/bin/env python3
"""MonoMI factory banks 2-4 (Industrial, Ambient, Techno/Trance).

Writes src/genre_presets.h from tools/genre_songs.py. MonoMI is a
three-oscillator monophonic synth, so each patch plays one part of the shared
song: a bass line, a lead or an arpeggio. Held lead notes ('-') are re-struck
each step on patches marked legato; with full sustain and a long release they
join into one line, and glide links the pitches.

Run: python3 tools/genre_patches.py  (from monomi-firmware)
"""
from pathlib import Path
import genre_songs as G

ROOT = Path(__file__).resolve().parents[1]
SINE, TRI, SAW, PULSE = range(4)
LADM, LPM, HP, LADDER, BP = range(5)
LSINE, LTRI, LSAW, LSQ, LSH = range(5)
# fe_init values; edits equal to these are omitted (fp_load starts from fe_init).
DEFAULTS = {**{b + k: v for b in (0, 6, 12) for k, v in enumerate((1, 2, 0, 0, .33, .5))},
            18: 1, 19: 0, 20: 1200, 21: .3, 22: 0, 23: 0, 24: 0, 25: 1, 26: 0, 27: 0, 28: 1200, 29: .3, 30: 0, 31: 0,
            32: 0, 33: 1, 34: 1, 35: 4, 36: 8, 37: 64, 38: 12, 41: 1, 42: 4, 43: 8, 44: 64, 45: 12, 46: 2, 47: 1,
            48: 1, 49: 4, 50: 8, 51: 64, 52: 12, 53: 2, 54: 1, 55: 0, 56: 0, 57: 0,
            **{58 + 6 * i + k: v for i in range(3) for k, v in enumerate((0, 0, 1, 0, 0, 4))},
            76: .5, 77: 0, 78: 100}
T_CUT, T_RES, T_MORPH, T_ENV, T_POL, T_GLIDE, T_O1, T_O2, T_O3, T_M1, T_M2, T_M3, T_P1, T_P2, T_P3 = range(15)


def mono(name, part, octave, waves=(SAW, SAW, PULSE), octs=(0, 0, 1), cents=(0, 7, 0), mix=(.45, .4, .3),
         pwm=(.5, .5, .5), f1=(LADDER, 600, .4, .1), f2=None, env=(0, 6, 20, 6, 2.5), amp=(0, 8, 96, 6),
         lfo=(), glide=0, level=.6, fx=(0, 0, 0, 0, 104, 0, 0), legato=False, env2=None, parallel=0):
    e = {}
    for i in range(3):
        b = i * 6
        e.update({b: 1 if mix[i] > 0 else 0, b + 1: waves[i], b + 2: octs[i], b + 3: cents[i], b + 4: mix[i], b + 5: pwm[i]})
    mode, cut, res, drive = f1
    e.update({18: 1, 19: mode, 20: cut, 21: res, 22: 0, 23: drive, 24: drive * .4, 25: 1})
    if f2:
        m2, c2, r2, d2 = f2
        e.update({26: 1, 27: m2, 28: c2, 29: r2, 31: d2})
    a, d, s, r = amp
    e.update({34: 1, 35: a, 36: d, 37: s, 38: r})
    ea, ed, es, er, amt = env
    e.update({41: 1, 42: ea, 43: ed, 44: es, 45: er, 46: amt, 47: 1})
    if env2:
        e.update({48: 1, 49: env2[0], 50: env2[1], 51: env2[2], 52: env2[3], 53: env2[4], 54: 1, 56: 1})
    e[55] = parallel
    e[57] = 2 if f2 and not env2 else 0
    for k, l in enumerate(lfo):
        shape, target, rate, depth, sync = l
        b = 58 + 6 * k
        e.update({b: shape, b + 1: target, b + 3: depth, b + 4: sync})
        if sync:
            e[b + 5] = rate
        else:
            e[b + 2] = rate
    e.update({76: level, 77: glide, 78: 100})
    e = {k: v for k, v in e.items() if DEFAULTS.get(k) != v}
    assert len(e) <= 47, (name, len(e))
    return dict(name=name, part=part, octave=octave, edits=e, fx=fx, legato=legato)


D = [
 # ---- Industrial (E minor) ----
 mono('HAMMER BASS', 'bass', 2, (SAW, PULSE, PULSE), (0, 0, 1), (0, -6, 0), (.5, .35, .35), (.5, .3, .5),
      (LADDER, 420, .55, .25), env=(0, 3, 0, 3, 3.2), amp=(0, 4, 70, 3), level=0.87, fx=(18, 0, 10, 8, 104, 0, 0)),
 mono('CLANG LEAD', 'lead', 4, (PULSE, SAW, PULSE), (0, 0, 1), (0, 5, -5), (.45, .35, .2), (.18, .5, .7),
      (BP, 1400, 2.4, .2), env=(0, 4, 10, 4, 1.8), amp=(0, 6, 80, 5), lfo=[(LSQ, T_P1, 4, .4, 1)],
      level=0.44, fx=(14, 0, 30, 18, 104, 0, 0)),
 mono('CONVEYOR SUB', 'bass', 2, (TRI, SAW, SINE), (0, 0, 1), (0, 0, 0), (.5, .25, .5), (.5, .5, .5),
      (LADDER, 300, .5, .15), env=(0, 10, 12, 8, 2.2), amp=(0, 12, 100, 10), glide=40, level=0.95,
      fx=(8, 0, 18, 20, 104, 0, 0), legato=True),
 mono('ACID FORGE', 'bass', 2, (SAW, SAW, PULSE), (0, 0, 1), (0, 0, 0), (.6, 0, .25), (.5, .5, .5),
      (LADDER, 330, .82, .3), env=(0, 3, 0, 2, 4.4), amp=(0, 6, 100, 2), lfo=[(LTRI, T_ENV, 32, .35, 1)],
      glide=60, level=0.92, fx=(22, 0, 24, 12, 104, 0, 0)),
 mono('SOOT PULSE', 'bass', 2, (PULSE, SAW, PULSE), (0, 0, 1), (0, 9, 0), (.45, .4, .4), (.25, .5, .5),
      (LADDER, 360, .45, .45), env=(0, 2, 8, 2, 2.6), amp=(0, 3, 90, 2), level=0.61, fx=(30, 0, 0, 12, 104, 0, 0)),
 mono('PISTON BASS', 'bass', 2, (SAW, PULSE, TRI), (0, 0, 1), (0, -4, 0), (.5, .3, .4), (.5, .35, .5),
      (LADM, 700, .35, .1), env=(0, 2, 0, 2, 2.0), amp=(0, 3, 0, 3), level=0.94, fx=(10, 0, 14, 6, 104, 0, 0)),
 mono('ARC STAB', 'bass', 2, (SAW, SAW, SAW), (0, 0, 1), (0, 12, -12), (.4, .3, .4), (.5, .5, .5),
      (HP, 140, 1.2, .5), f2=(LADDER, 1100, .3, .2), env=(0, 2, 0, 2, 2.8), amp=(0, 2, 60, 2),
      level=0.89, fx=(24, 0, 20, 14, 104, 0, 0)),
 mono('COIL CHANT', 'lead', 4, (SAW, SAW, TRI), (0, 0, 1), (-8, 8, 0), (.4, .4, .3), (.5, .5, .5),
      (LPM, 1300, 1.6, .15), env=(4, 16, 40, 10, 1.4), amp=(2, 12, 110, 10),
      lfo=[(LSINE, T_O1, 5.2, .06, 0), (LTRI, T_CUT, 16, .3, 1)], glide=90, level=0.25,
      fx=(10, 22, 26, 34, 104, 0, 0), legato=True),
 mono('FOUNDRY ARP', 'lead', 4, (PULSE, PULSE, SAW), (0, 1, 0), (0, 0, 7), (.4, .3, .3), (.12, .5, .5),
      (LADDER, 1300, .5, .3), env=(0, 2, 0, 2, 2.4), amp=(0, 4, 70, 3), level=1.00, fx=(20, 0, 30, 14, 104, 0, 0)),
 mono('BOUNCE LEAD', 'lead', 4, (SAW, PULSE, SINE), (0, 0, 1), (0, -7, 0), (.45, .3, .4), (.5, .4, .5),
      (LADDER, 1100, .5, .1), env=(0, 3, 20, 4, 2.0), amp=(0, 5, 90, 4), glide=25, level=1.00,
      fx=(6, 0, 38, 18, 104, 0, 0)),
 mono('SLAG BASS', 'bass', 2, (SAW, SAW, SINE), (0, 0, 1), (-10, 10, 0), (.4, .4, .45), (.5, .5, .5),
      (LADDER, 240, .4, .35), env=(8, 24, 30, 16, 2.0), amp=(4, 16, 110, 16), glide=120, level=0.57,
      fx=(16, 14, 8, 40, 104, 0, 0), legato=True),
 mono('LEAK WHISTLE', 'lead', 4, (TRI, PULSE, SAW), (0, 0, 0), (0, 3, -3), (.4, .3, .25), (.5, .2, .5),
      (BP, 2000, 3.0, .1), env=(2, 12, 30, 8, 1.6), amp=(2, 10, 100, 8), lfo=[(LSH, T_CUT, 2, .5, 1)],
      level=0.86, fx=(4, 0, 40, 30, 104, 0, 0), legato=True),
 mono('RELAY CLICKS', 'arp', 4, (PULSE, SAW, PULSE), (0, 1, 0), (0, 0, 12), (.4, .3, .25), (.1, .5, .3),
      (LADDER, 1900, .65, .2), env=(0, 1, 0, 1, 2.6), amp=(0, 3, 40, 3), level=1.00, fx=(12, 0, 26, 16, 104, 0, 0)),
 mono('ROLLING IRON', 'bass', 2, (SAW, PULSE, SAW), (0, 0, 1), (0, 0, 5), (.5, .3, .3), (.5, .4, .5),
      (LADDER, 500, .6, .3), env=(0, 3, 4, 3, 2.8), amp=(0, 5, 80, 3), lfo=[(LSINE, T_CUT, 24, .25, 1)],
      level=1.00, fx=(16, 0, 18, 14, 104, 0, 0)),
 mono('GLITCH ARP', 'arp', 4, (SAW, PULSE, PULSE), (0, 0, 1), (0, 19, 0), (.4, .3, .3), (.5, .25, .6),
      (LADM, 1600, .4, .2), env=(0, 2, 0, 2, 2.0), amp=(0, 3, 0, 3), lfo=[(LSH, T_P2, 1, .6, 1)],
      level=0.71, fx=(20, 0, 34, 20, 104, 0, 0)),
 mono('SHIFT ANTHEM', 'lead', 4, (SAW, SAW, PULSE), (0, 0, 1), (-6, 6, 0), (.4, .4, .3), (.5, .5, .4),
      (LADDER, 1500, .35, .2), env=(0, 8, 40, 6, 1.6), amp=(0, 10, 110, 8), lfo=[(LSINE, T_O2, 5.5, .05, 0)],
      glide=40, level=0.60, fx=(12, 20, 32, 30, 104, 0, 0), legato=True),
 # ---- Ambient (D dorian) ----
 mono('MIST FLUTE', 'lead', 4, (TRI, SINE, PULSE), (0, 1, 0), (0, 0, 4), (.5, .3, .15), (.5, .5, .3),
      (LPM, 1800, .6, 0), env=(10, 30, 60, 30, 1.0), amp=(12, 30, 110, 40), lfo=[(LSINE, T_O1, 4.8, .05, 0)],
      glide=150, level=0.27, fx=(0, 30, 30, 90, 104, 0, 0), legato=True),
 mono('GLACIER SUB', 'bass', 2, (SINE, TRI, SINE), (0, 0, 1), (0, 0, 0), (.5, .3, .4), (.5, .5, .5),
      (LPM, 500, .4, 0), env=(16, 40, 60, 40, .8), amp=(16, 40, 120, 48), glide=200, level=0.34,
      fx=(0, 20, 10, 70, 104, 0, 0), legato=True),
 mono('TIDAL VOICE', 'lead', 4, (SAW, SAW, TRI), (0, 0, 1), (-5, 5, 0), (.35, .35, .35), (.5, .5, .5),
      (LPM, 900, 1.0, 0), env=(16, 40, 50, 40, 1.4), amp=(16, 32, 110, 40), lfo=[(LSINE, T_CUT, .12, .35, 0)],
      glide=180, level=0.32, fx=(0, 40, 24, 96, 104, 0, 0), legato=True),
 mono('REED BREATH', 'lead', 4, (PULSE, TRI, SAW), (0, 0, 1), (0, 6, -6), (.35, .4, .2), (.35, .5, .5),
      (BP, 1100, 1.4, 0), env=(20, 40, 70, 40, .8), amp=(20, 40, 120, 48), lfo=[(LTRI, T_P1, .3, .4, 0)],
      glide=160, level=0.51, fx=(0, 36, 20, 100, 104, 0, 0), legato=True),
 mono('ECLIPSE LINE', 'lead', 3, (SAW, PULSE, SINE), (0, 0, 1), (0, -3, 0), (.4, .3, .4), (.5, .3, .5),
      (LADDER, 700, .5, .05), env=(6, 24, 30, 20, 1.6), amp=(6, 24, 100, 24), glide=120, level=0.53,
      fx=(0, 24, 30, 84, 104, 0, 0), legato=True),
 mono('PAPER KITE', 'lead', 5, (SINE, TRI, SINE), (0, 0, 0), (0, 702, 1200), (.5, .25, .15), (.5, .5, .5),
      (LPM, 3000, .4, 0), env=(8, 30, 60, 30, .6), amp=(8, 30, 110, 40), lfo=[(LSINE, T_O1, 5.0, .04, 0)],
      glide=140, level=0.34, fx=(0, 46, 32, 100, 104, 0, 0), legato=True),
 mono('ORBIT BASS', 'bass', 2, (TRI, SAW, SINE), (0, 0, 1), (0, 4, 0), (.5, .2, .45), (.5, .5, .5),
      (LADDER, 420, .35, 0), env=(10, 30, 40, 30, 1.2), amp=(10, 30, 110, 40), glide=160, level=0.61,
      fx=(0, 26, 16, 70, 104, 0, 0), legato=True),
 mono('HORIZON SOLO', 'lead', 4, (SAW, TRI, PULSE), (0, 0, 1), (-4, 4, 0), (.35, .4, .25), (.5, .5, .4),
      (LPM, 1200, .7, 0), env=(24, 48, 60, 48, 1.0), amp=(24, 48, 120, 64), lfo=[(LSINE, T_CUT, .08, .3, 0)],
      glide=220, level=0.29, fx=(0, 44, 26, 110, 104, 0, 0), legato=True),
 mono('CANOPY BASS', 'bass', 2, (SINE, TRI, PULSE), (0, 0, 1), (0, 0, 0), (.5, .3, .2), (.5, .5, .3),
      (LPM, 650, .5, 0), env=(4, 20, 40, 16, 1.4), amp=(4, 20, 100, 24), glide=100, level=0.57,
      fx=(0, 20, 20, 74, 104, 0, 0)),
 mono('CHOIR SOLO', 'lead', 4, (SAW, SAW, SAW), (0, 0, 1), (-9, 9, 0), (.35, .35, .3), (.5, .5, .5),
      (BP, 1000, 1.2, 0), f2=(LPM, 2400, .4, 0), env=(24, 40, 70, 40, .6), amp=(24, 40, 120, 56),
      lfo=[(LSINE, T_O2, 4.4, .05, 0)], glide=200, level=0.60, fx=(0, 48, 18, 110, 104, 0, 0), legato=True),
 mono('POOL BASS', 'bass', 2, (TRI, SINE, SAW), (0, 1, 0), (0, 0, 0), (.45, .45, .15), (.5, .5, .5),
      (LPM, 380, .5, 0), env=(12, 36, 50, 36, 1.0), amp=(12, 36, 120, 48), glide=180, level=0.25,
      fx=(0, 18, 12, 80, 104, 0, 0), legato=True),
 mono('VELVET HORN', 'lead', 4, (SAW, PULSE, SAW), (0, 0, 1), (0, -5, 5), (.4, .3, .3), (.5, .4, .5),
      (LADDER, 900, .4, .05), env=(14, 36, 50, 30, 1.5), amp=(14, 36, 110, 40), glide=140, level=0.51,
      fx=(0, 34, 20, 90, 104, 0, 0), legato=True),
 mono('RAIN BASS', 'bass', 2, (SINE, TRI, SINE), (0, 0, 1), (0, 0, 0), (.5, .35, .35), (.5, .5, .5),
      (LPM, 450, .3, 0), env=(6, 30, 40, 30, 1.0), amp=(6, 30, 110, 40), glide=160, level=0.26,
      fx=(0, 24, 24, 80, 104, 0, 0), legato=True),
 mono('AURORA LEAD', 'lead', 5, (TRI, SAW, SINE), (0, 1, 0), (0, 5, 1200), (.45, .25, .2), (.5, .5, .5),
      (LPM, 2200, .8, 0), env=(10, 30, 50, 30, 1.0), amp=(10, 30, 110, 48), lfo=[(LTRI, T_O1, 5.4, .05, 0)],
      glide=160, level=0.33, fx=(0, 50, 34, 100, 104, 0, 0), legato=True),
 mono('BLOOM SOLO', 'lead', 4, (SAW, TRI, SINE), (0, 0, 1), (-3, 3, 0), (.35, .4, .35), (.5, .5, .5),
      (LADDER, 600, .55, 0), env=(12, 48, 60, 48, 1.6), amp=(12, 40, 120, 48), glide=240, level=0.91,
      fx=(0, 30, 10, 110, 104, 0, 0), legato=True),
 mono('FAREWELL SUB', 'bass', 2, (TRI, SINE, SAW), (0, 1, 0), (0, 0, 0), (.45, .45, .15), (.5, .5, .5),
      (LPM, 520, .4, 0), env=(10, 30, 50, 30, 1.0), amp=(10, 30, 120, 40), glide=150, level=0.26,
      fx=(0, 22, 16, 86, 104, 0, 0), legato=True),
 # ---- Techno/Trance (A minor) ----
 mono('ROLLER BASS', 'bass', 2, (SAW, PULSE, SINE), (0, 0, 1), (0, 0, 0), (.45, .3, .45), (.5, .4, .5),
      (LADDER, 560, .5, .15), env=(0, 3, 0, 2, 2.6), amp=(0, 5, 90, 3), level=1.00, fx=(4, 0, 10, 4, 104, 0, 0)),
 mono('ACID HALO', 'bass', 2, (SAW, SAW, PULSE), (0, 0, 1), (0, 0, 0), (.6, 0, .2), (.5, .5, .5),
      (LADDER, 300, .88, .3), env=(0, 2, 0, 2, 4.8), amp=(0, 5, 110, 2), lfo=[(LSINE, T_CUT, 64, .45, 1)],
      glide=55, level=0.91, fx=(18, 0, 30, 10, 104, 0, 0)),
 mono('TUNNEL BASS', 'bass', 2, (PULSE, SAW, SINE), (0, 0, 1), (0, 5, 0), (.4, .35, .45), (.3, .5, .5),
      (LADDER, 460, .45, .2), env=(0, 2, 0, 2, 2.2), amp=(0, 3, 40, 2), level=0.79, fx=(8, 0, 8, 4, 104, 0, 0)),
 mono('BERLIN SEQ', 'arp', 3, (SAW, PULSE, SAW), (0, 0, 1), (0, 7, 0), (.45, .3, .3), (.5, .4, .5),
      (LADDER, 520, .62, .1), env=(0, 3, 0, 3, 3.0), amp=(0, 4, 40, 3), lfo=[(LTRI, T_CUT, 128, .6, 1)],
      level=0.70, fx=(0, 10, 40, 24, 104, 0, 0)),
 mono('RISE LEAD', 'lead', 5, (SAW, SAW, SAW), (0, 0, 1), (-12, 12, 0), (.35, .35, .35), (.5, .5, .5),
      (LPM, 3500, .4, .1), env=(0, 12, 60, 10, 1.0), amp=(0, 12, 110, 10), lfo=[(LSINE, T_O1, 5.6, .05, 0)],
      glide=50, level=0.39, fx=(0, 30, 34, 40, 104, 0, 0), legato=True),
 mono('GRID PLUCK', 'bass', 2, (PULSE, SAW, TRI), (0, 0, 1), (0, 0, 0), (.4, .35, .4), (.2, .5, .5),
      (LADM, 600, .5, .1), env=(0, 2, 0, 2, 2.6), amp=(0, 3, 30, 2), level=0.94, fx=(0, 12, 26, 14, 104, 0, 0)),
 mono('DRIFT LEAD', 'lead', 5, (SAW, PULSE, SAW), (0, 0, 1), (0, -8, 8), (.4, .3, .3), (.5, .3, .5),
      (LPM, 2800, .6, .05), env=(0, 10, 50, 8, 1.2), amp=(0, 10, 110, 10), lfo=[(LSINE, T_P2, 2, .5, 0)],
      glide=35, level=0.24, fx=(0, 26, 36, 36, 104, 0, 0), legato=True),
 mono('CHROME BASS', 'bass', 2, (SAW, SINE, PULSE), (0, 1, 0), (0, 0, 0), (.45, .4, .3), (.5, .5, .3),
      (LADDER, 640, .55, .2), env=(0, 3, 0, 3, 2.4), amp=(0, 6, 100, 4), level=1.00, fx=(6, 0, 12, 8, 104, 0, 0)),
 mono('TRANSIT LEAD', 'lead', 4, (PULSE, SAW, SINE), (0, 0, 1), (0, 4, 0), (.4, .35, .3), (.3, .5, .5),
      (LADDER, 1000, .5, .1), env=(0, 6, 20, 8, 1.6), amp=(0, 8, 90, 12), glide=30, level=0.56,
      fx=(0, 18, 46, 40, 104, 0, 0), legato=True),
 mono('STREAM BASS', 'bass', 2, (SAW, PULSE, SINE), (0, 0, 1), (0, 0, 0), (.45, .3, .45), (.5, .3, .5),
      (LADDER, 480, .6, .2), env=(0, 2, 0, 2, 3.0), amp=(0, 4, 90, 3), level=1.00, fx=(6, 0, 12, 6, 104, 0, 0)),
 mono('MIRAGE BASS', 'bass', 2, (TRI, SAW, SINE), (0, 0, 1), (0, 0, 0), (.45, .3, .45), (.5, .5, .5),
      (LADDER, 500, .5, .1), env=(0, 4, 10, 4, 2.0), amp=(0, 6, 80, 4), glide=20, level=0.85,
      fx=(0, 14, 20, 16, 104, 0, 0)),
 mono('SKYLINE LEAD', 'lead', 5, (SAW, SAW, PULSE), (0, 0, 1), (-7, 7, 0), (.35, .35, .3), (.5, .5, .5),
      (LPM, 4000, .4, .1), env=(0, 10, 70, 10, .8), amp=(0, 10, 120, 10), lfo=[(LSINE, T_O2, 5.8, .05, 0)],
      glide=45, level=0.28, fx=(0, 34, 36, 40, 104, 0, 0), legato=True),
 mono('LOW FREQ SUB', 'bass', 1, (SINE, TRI, SINE), (0, 0, 0), (0, 0, 1200), (.6, .3, .15), (.5, .5, .5),
      (LPM, 260, .3, .1), env=(0, 8, 30, 8, 1.0), amp=(0, 10, 110, 8), glide=30, level=0.43,
      fx=(4, 0, 6, 4, 104, 0, 0)),
 mono('PHASE LEAD', 'lead', 4, (PULSE, PULSE, SAW), (0, 0, 1), (0, 7, 0), (.4, .35, .3), (.15, .4, .5),
      (LADDER, 1200, .55, .1), env=(0, 4, 10, 4, 2.0), amp=(0, 5, 70, 5), lfo=[(LTRI, T_P1, 12, .5, 1)],
      level=0.53, fx=(0, 20, 38, 28, 104, 0, 0)),
 mono('SUNRISE BASS', 'bass', 2, (SAW, TRI, SINE), (0, 0, 1), (0, 0, 0), (.4, .35, .45), (.5, .5, .5),
      (LADDER, 560, .4, .1), env=(0, 6, 20, 6, 1.6), amp=(0, 8, 100, 6), glide=25, level=0.83,
      fx=(0, 16, 16, 24, 104, 0, 0)),
 mono('ASCENT ARP', 'arp', 4, (SAW, PULSE, SAW), (0, 0, 1), (0, -5, 12), (.4, .3, .3), (.5, .3, .5),
      (LADDER, 1500, .45, .1), env=(0, 3, 0, 3, 2.0), amp=(0, 4, 50, 4), lfo=[(LSINE, T_CUT, 128, .5, 1)],
      level=0.57, fx=(0, 24, 38, 34, 104, 0, 0)),
]


def sequence(genre, song, part, octave, legato):
    steps = [0] * 128
    for step, note, accent, hold in G.events(genre, song, part, octave):
        for k in range(hold + 1 if legato else 1):
            steps[step + k] = note + 1
    return steps


def c_float(v):
    if float(v).is_integer():
        return str(int(v))
    return repr(round(float(v), 4)) + 'f'


def main():
    assert len(D) == 48 and len({d['name'] for d in D}) == 48
    out = ['/* SPDX-License-Identifier: GPL-3.0-only',
           ' * Generated by tools/genre_patches.py from tools/genre_songs.py. Do not edit.',
           ' * Factory banks 2-4: sound edits applied after fe_init, effects, and an',
           ' * eight-bar phrase. Note bytes are MIDI+1, zero is a rest. */',
           '#ifndef MONOMI_GENRE_PRESETS_H', '#define MONOMI_GENRE_PRESETS_H',
           'typedef struct {const char *name;unsigned tempo;fp_edit edits[48];signed char fx[7];unsigned char steps[128];} fp_genre;',
           '#define FP_GENRE_NAMES ' + ','.join(f'"{d["name"]}"' for d in D),
           'static const fp_genre genre[48]={']
    for i, d in enumerate(D):
        assert len(d['name']) <= 12, d['name']
        genre, slot = divmod(i, 16)
        song = G.SONGS[genre][slot]
        steps = sequence(genre, song, d['part'], d['octave'], d['legato'])
        assert all(steps[p * 16:p * 16 + 16] != [0] * 16 for p in range(8)), d['name']
        edits = ','.join(f'{{{k},{c_float(v)}}}' for k, v in sorted(d['edits'].items())) + ',{255,0}'
        out.append(f' /* {G.GENRES[genre].title()} {slot + 1}: {d["name"]} — {d["part"]} */')
        rows = ','.join(str(v) for v in steps)
        out.append(f' {{"{d["name"]}",{G.TEMPOS[genre][slot]},{{{edits}}},{{{",".join(str(v) for v in d["fx"])}}},\n  {{{rows}}}}}' + (',' if i < 47 else ''))
    out += ['};', '#endif']
    (ROOT / 'src/genre_presets.h').write_text('\n'.join(out) + '\n')
    for i, d in enumerate(D):
        print(f'{i // 16 + 2}.{i % 16 + 1:02d} {d["name"]:13s} {d["part"]}')


if __name__ == '__main__':
    main()
