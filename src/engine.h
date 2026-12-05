/* SPDX-License-Identifier: GPL-3.0-only */
#ifndef MONOMI_ENGINE_H
#define MONOMI_ENGINE_H
#include <stdint.h>
#define FE_RATE 44100
#define FE_VOICES 1
/* Three oscillators (enable,wave,octave,cents,mix,pwm), two filters
 * (enable,mode,cutoff,Q,morph,drive,envelope-drive,pre), three envelopes
 * (enable,attack,decay,sustain,release,amount,polarity), routing, three LFOs. */
enum {ME_OSC=0,ME_FILTER=18,ME_ENV=34,ME_ROUTE=55,ME_LFO=58,ME_LEVEL=76,ME_GLIDE,ME_PROB,FE_COUNT};
typedef struct {const char *label;float lo,hi,initial;unsigned discrete;} me_param;
extern const me_param me_params[FE_COUNT];
typedef struct {float level;unsigned stage,pos;} me_env;
typedef struct {float low,band,ladder[4],detector;} me_filter;
typedef struct {float param[FE_COUNT],bend,glide,tempo,freq,target,phase[3],lphase[3],sh[3],smooth;
 me_env env[3];me_filter filter[2];unsigned down,active,owner,rng;} fe_engine;
void fe_init(fe_engine*);
int fe_set(fe_engine*,unsigned,float);
void fe_on(fe_engine*,unsigned,unsigned);
void fe_off(fe_engine*,unsigned);
void fe_release(fe_engine*);
void fe_render(fe_engine*,int32_t*,unsigned);
unsigned fe_count(const fe_engine*);
float fe_note(unsigned);
float fe_wave(unsigned,float);
void fe_worker_hooks(int (*)(void (*)(void*),void*),int (*)(void));
unsigned fe_worker_stats(unsigned);
#endif
