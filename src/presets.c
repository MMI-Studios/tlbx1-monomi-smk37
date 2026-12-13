/* SPDX-License-Identifier: GPL-3.0-only */
#include "presets.h"
#include "effects.h"
/* Named, deterministic sound recipes. */
typedef struct { unsigned char param; float value; } fp_edit;
#include "genre_presets.h"
const char*const fp_names[FP_COUNT]={"INIT MONO","ROUND BASS","DETUNE LEAD","PWM MOTION","SLOW SWELL","DUAL FILTER","SAMPLE HOLD","OPEN TRIAD","SOFT TRIANGLE","SQUARE CORE","SAW STACK","LOW FIFTH","SHORT PLUCK","ROUND REED","WARM ORGAN","SLOW PWM",FP_GENRE_NAMES};
/* Named, deterministic sound recipes; the original eight remain unchanged. */
static const fp_edit extra[8][25]={
 {{1,1},{7,1},{13,1},{9,0},{15,0},{20,1600},{35,1},{36,40},{37,90},{38,24},{255,0}},
 {{1,3},{7,3},{13,3},{9,0},{15,0},{20,1200},{35,1},{36,40},{37,90},{38,24},{255,0}},
 {{1,2},{7,2},{13,2},{9,7},{15,-7},{20,2200},{35,1},{36,40},{37,90},{38,24},{255,0}},
 {{1,1},{7,1},{13,1},{9,700},{15,0},{20,650},{35,1},{36,40},{37,90},{38,24},{255,0}},
 {{1,2},{7,1},{13,1},{9,3},{15,-3},{20,2400},{35,1},{36,14},{37,0},{38,8},{255,0}},
 {{1,3},{7,1},{13,1},{9,-5},{15,5},{20,1500},{35,1},{36,40},{37,90},{38,24},{255,0}},
 {{1,1},{7,3},{13,1},{9,0},{15,1200},{20,1800},{35,1},{36,40},{37,90},{38,24},{255,0}},
 {{1,3},{7,3},{13,3},{9,4},{15,-4},{20,1600},{35,24},{36,40},{37,90},{38,24},{59,12},{60,0.22f},{61,0.55f},{255,0}},
};
const uint8_t *fp_sequence(unsigned n){return n>=16&&n<64?genre[n-16].steps:0;}
unsigned fp_tempo(unsigned n){return n>=16&&n<64?genre[n-16].tempo:0;}
void fp_load(fe_engine*e,unsigned n){if(n>=FP_COUNT)return;fe_init(e);vf_fx_init();
 if(n>=16){const fp_genre*g=&genre[n-16];for(unsigned i=0;i<48&&g->edits[i].param!=255;i++)fe_set(e,g->edits[i].param,g->edits[i].value);for(unsigned i=0;i<7;i++)vf_fx_set(i,g->fx[i]);return;}
 if(n==1){fe_set(e,1,3);fe_set(e,2,1);fe_set(e,20,350);fe_set(e,35,0);}
 if(n==2){fe_set(e,9,7);fe_set(e,15,-7);fe_set(e,ME_GLIDE,80);}
 if(n==3){fe_set(e,1,3);fe_set(e,ME_LFO+1,12);fe_set(e,ME_LFO+2,.6f);fe_set(e,ME_LFO+3,.7f);}
 if(n==4){fe_set(e,35,32);fe_set(e,38,48);fe_set(e,ME_LFO+3,.6f);fe_set(e,ME_LFO+2,.1f);}
 if(n==5){fe_set(e,26,1);fe_set(e,27,2);fe_set(e,28,700);fe_set(e,ME_ROUTE,1);}
 if(n==6){fe_set(e,ME_LFO,4);fe_set(e,ME_LFO+3,.9f);fe_set(e,ME_LFO+2,4);}
 if(n==7){fe_set(e,9,400);fe_set(e,15,700);fe_set(e,18,0);}
 if(n>=8){const fp_edit *p=extra[n-8];for(unsigned i=0;i<25&&p[i].param!=255;i++)fe_set(e,p[i].param,p[i].value);}
}
