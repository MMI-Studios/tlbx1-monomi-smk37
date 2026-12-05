/* SPDX-License-Identifier: GPL-3.0-only */
#include "presets.h"
#include "effects.h"
const char*const fp_names[FP_COUNT]={"INIT MONO","ROUND BASS","DETUNE LEAD","PWM MOTION","SLOW SWELL","DUAL FILTER","SAMPLE HOLD","OPEN TRIAD"};
void fp_load(fe_engine*e,unsigned n){if(n>=FP_COUNT)return;fe_init(e);vf_fx_init();
 if(n==1){fe_set(e,1,3);fe_set(e,2,1);fe_set(e,20,350);fe_set(e,35,0);}
 if(n==2){fe_set(e,9,7);fe_set(e,15,-7);fe_set(e,ME_GLIDE,80);}
 if(n==3){fe_set(e,1,3);fe_set(e,ME_LFO+1,12);fe_set(e,ME_LFO+2,.6f);fe_set(e,ME_LFO+3,.7f);}
 if(n==4){fe_set(e,35,32);fe_set(e,38,48);fe_set(e,ME_LFO+3,.6f);fe_set(e,ME_LFO+2,.1f);}
 if(n==5){fe_set(e,26,1);fe_set(e,27,2);fe_set(e,28,700);fe_set(e,ME_ROUTE,1);}
 if(n==6){fe_set(e,ME_LFO,4);fe_set(e,ME_LFO+3,.9f);fe_set(e,ME_LFO+2,4);}
 if(n==7){fe_set(e,9,400);fe_set(e,15,700);fe_set(e,18,0);}
}
