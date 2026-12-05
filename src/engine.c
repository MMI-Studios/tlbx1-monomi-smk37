/* SPDX-License-Identifier: GPL-3.0-only
 * Desktop MonoMI oscillator, modulation and routing model. Bounded embedded
 * filters replace FunDSP units; coefficients update once per <=32-frame block.
 * No allocation, voice shedding or synth dependencies on sibling projects. */
#include "engine.h"
#include "sine_table.h"
#include "saturation_table.h"
#define P(n,l,h,v,d) {n,l,h,v,d}
#define OSC(n) P(n " ON",0,1,1,1),P(n " WAVE",0,3,2,1),P(n " OCTAVE",0,2,0,1),P(n " CENTS",-1200,1200,0,0),P(n " MIX",0,1,.33f,0),P(n " PWM",.05f,.95f,.5f,0)
#define FIL(n,on) P(n " ON",0,1,on,1),P(n " MODE",0,4,0,1),P(n " CUTOFF",20,20000,1200,0),P(n " RES",.1f,8,.3f,0),P(n " MORPH",0,1,0,0),P(n " DRIVE",0,1,0,0),P(n " ENV DRIVE",0,1,0,0),P(n " PRE",0,1,1,1)
#define ENV(n) P(n " ON",0,1,1,1),P(n " ATTACK",0,128,4,0),P(n " DECAY",0,128,8,0),P(n " SUSTAIN",0,128,64,0),P(n " RELEASE",0,128,12,0),P(n " AMOUNT",0,8,2,0),P(n " POLARITY",-1,1,1,0)
#define LFO(n) P(n " SHAPE",0,4,0,1),P(n " TARGET",0,14,0,1),P(n " RATE",.01f,20,1,0),P(n " DEPTH",0,1,0,0),P(n " SYNC",0,1,0,1),P(n " STEPS",1,128,4,1)
const me_param me_params[FE_COUNT]={OSC("O1"),OSC("O2"),OSC("O3"),FIL("F1",1),FIL("F2",0),P("AMP ON",0,1,1,1),P("AMP ATTACK",0,128,4,0),P("AMP DECAY",0,128,8,0),P("AMP SUSTAIN",0,128,64,0),P("AMP RELEASE",0,128,12,0),P("",0,0,0,1),P("",0,0,0,1),ENV("ENV1"),ENV("ENV2"),P("PARALLEL",0,1,0,1),P("INDEP ENV",0,1,0,1),P("ENV TARGET",0,2,0,1),LFO("L1"),LFO("L2"),LFO("L3"),P("LEVEL",0,1,.5f,0),P("GLIDE MS",0,1000,0,0),P("PROB %",0,100,100,0)};
static float clamp(float x,float lo,float hi){return x<lo?lo:x>hi?hi:x;}
static float absf(float x){return x<0?-x:x;}
static float exp2fast(float x){x=clamp(x,-10,10);int n=(int)x;float f=(x-n)*.69314718056f;float y=1+f*(1+f*(.5f+f*(.166666667f+f*(.041666667f+f*(.008333333f+f*.001388889f)))));while(n>0){y*=2;--n;}while(n<0){y*=.5f;++n;}return y;}
static float sat(float x){float sign=x<0?-1:1;x*=sign;if(x>=8)return sign;float t=x*128;unsigned i=(unsigned)t;return sign*(fe_tanh[i]+(fe_tanh[i+1]-fe_tanh[i])*(t-i));}
float fe_note(unsigned n){float f=8.1757989f;for(unsigned i=0;i<n&&i<128;i++)f*=1.059463094f;return f;}
float fe_wave(unsigned w,float p){if(w==0){float x=p*512;unsigned i=(unsigned)x;return ve_sine[i]+(ve_sine[i+1]-ve_sine[i])*(x-i);}if(w==1)return 1-4*absf(p-.5f);if(w==2)return 2*p-1;return p<.5f?1:-1;}
void fe_init(fe_engine*e){unsigned char*b=(unsigned char*)e;for(unsigned i=0;i<sizeof *e;i++)b[i]=0;for(unsigned i=0;i<FE_COUNT;i++)e->param[i]=me_params[i].initial;e->tempo=120;e->freq=e->target=220;e->rng=0x91f33;}
int fe_set(fe_engine*e,unsigned p,float v){if(p>=FE_COUNT||!(v>=me_params[p].lo&&v<=me_params[p].hi))return 0;e->param[p]=me_params[p].discrete?(float)(unsigned)v:v;return 1;}
void fe_on(fe_engine*e,unsigned owner,unsigned note){e->owner=owner;e->target=fe_note(note);if(!e->active)e->freq=e->target;e->down=e->active=1;for(unsigned i=0;i<3;i++){e->env[i].stage=1;e->env[i].pos=0;}}
void fe_off(fe_engine*e,unsigned owner){if(e->owner==owner)e->down=0;}
void fe_release(fe_engine*e){e->down=0;}
unsigned fe_count(const fe_engine*e){return e->active;}
void fe_worker_hooks(int (*s)(void (*)(void*),void*),int (*j)(void)){(void)s;(void)j;}
unsigned fe_worker_stats(unsigned i){(void)i;return 0;}
/* Desktop ADSR uses step-based seconds and exponential timed release. Hardware
 * key release starts release immediately instead of a precomputed gate. */
static float envelope(me_env*v,const float*p,unsigned down,float step){
 if(!down&&v->stage&&v->stage!=4){v->stage=4;v->pos=0;}
 float a=p[1]*step,d=(p[2]<1?1:p[2])*step,r=(p[4]<1?1:p[4])*step,s=p[3]/128;
 if(v->stage==1){v->level+=1/(a<1?1:a);if(v->level>=1){v->level=1;v->stage=2;}}
 else if(v->stage==2){v->level-=(1-s)/(d<1?1:d);if(v->level<=s){v->level=s;v->stage=3;}}
 else if(v->stage==3)v->level=s;
 else if(v->stage==4){v->level*=1-1/(r<1?1:r);if(++v->pos>=(unsigned)r||v->level<.00001f){v->level=0;v->stage=0;}}
 return v->level;
}
typedef struct {float f,q,morph,drive,envdrive;unsigned mode,pre,on;} coeff;
static float filter(me_filter*s,float x,const coeff*c){
 s->detector=absf(x)>s->detector?absf(x):s->detector*.9988669f;
 float drive=1+8*clamp(c->drive+c->envdrive*s->detector,0,1),norm=sat(drive),dry=x;
 if(c->pre)x=sat(x*drive)/norm;
 /* Stable state-variable integration with two substeps; bounded ladder
  * gives an embedded four-pole mode, not an exact FunDSP Moog clone. */
 float low=0,high=0,band=0;
 if(c->mode==0||c->mode==3){float z=sat(x-3.8f*clamp(c->q,0,1)*s->ladder[3]);for(unsigned i=0;i<4;i++){s->ladder[i]+=c->f*(z-s->ladder[i]);s->ladder[i]=clamp(s->ladder[i],-4,4);z=s->ladder[i];}low=z;high=x-z;}
 else {for(unsigned n=0;n<2;n++){high=x-s->low-s->band/c->q;s->band=clamp(s->band+c->f*high,-4,4);s->low=clamp(s->low+c->f*s->band,-4,4);}low=s->low;band=s->band;}
 float y=c->mode<2?low*(1-c->morph)+high*c->morph:c->mode==2?high:c->mode==3?low:band;
 if(!c->pre)y=sat(y*drive)/norm;
 return c->on?y:dry;
}
void fe_render(fe_engine*e,int32_t*out,unsigned frames){
 const float*p=e->param;float mod[15]={0};
 for(unsigned i=0;i<3;i++){const float*l=p+ME_LFO+i*6;float rate=l[4]?e->tempo/(15*l[5]):l[2];e->lphase[i]+=rate*frames/FE_RATE;while(e->lphase[i]>=1){e->lphase[i]-=1;e->rng^=e->rng<<13;e->rng^=e->rng>>17;e->rng^=e->rng<<5;e->sh[i]=(e->rng&65535)/32767.5f-1;}mod[(unsigned)l[1]]=(l[0]==4?e->sh[i]:fe_wave((unsigned)l[0],e->lphase[i]))*l[3];}
 float step=FE_RATE*15/e->tempo,inc[3],mix[3],pwm[3],sum=0;
 float glide=clamp(p[ME_GLIDE]+e->glide*1000+mod[5]*500,0,1000),g=glide<=0?1:1/(1+glide*44.1f);
 for(unsigned i=0;i<3;i++){const float*o=p+i*6;inc[i]=exp2fast(clamp(o[3]+mod[6+i]*100,-1200,1200)/1200+e->bend/1200)/(1u<<(unsigned)o[2])/FE_RATE;mix[i]=o[0]?clamp(o[4]+mod[9+i],0,1):0;pwm[i]=clamp(o[5]+mod[12+i]*.45f,.05f,.95f);sum+=o[0]?o[4]:0;}
 if(sum<1)sum=1;
 coeff c[2];for(unsigned i=0;i<2;i++){const float*f=p+ME_FILTER+i*8;float env=0,amount=p[ME_ENV+7+5],pol=p[ME_ENV+7+6];
 if(i&&p[ME_ROUTE+1]){env=p[ME_ENV+14]?e->env[2].level:0;amount=p[ME_ENV+14+5];pol=p[ME_ENV+14+6];}
 else if(p[ME_ENV+7]&&(p[ME_ROUTE+1]||(i?p[ME_ROUTE+2]!=0:p[ME_ROUTE+2]!=1)))env=e->env[1].level;
 float cutoff=f[2];if(!i)cutoff=clamp(cutoff*(1+mod[0]),20,20000);
 cutoff=clamp(cutoff*exp2fast(env*clamp((amount+(!i?mod[3]*2:0))*(pol+(!i?mod[4]:0)),-8,8)),20,19845);
 float t=cutoff*(3.14159265f/FE_RATE);c[i].f=clamp(t/(1+t),.001f,.58f);c[i].q=clamp(f[3]+(!i?mod[1]*2:0),.1f,8);c[i].mode=(unsigned)f[1];c[i].on=(unsigned)f[0];c[i].morph=clamp(f[4]+(!i?mod[2]:0),0,1);c[i].drive=f[5];c[i].envdrive=f[6];c[i].pre=(unsigned)f[7];}
 for(unsigned k=0;k<frames;k++){
  e->freq+=(e->target-e->freq)*g;for(unsigned i=0;i<3;i++)envelope(&e->env[i],p+ME_ENV+i*7,e->down,step);
  float amp=p[ME_ENV]?e->env[0].level:e->down?1:0;e->smooth+=(amp-e->smooth)*.004525f;
  float x=0;for(unsigned i=0;i<3;i++){e->phase[i]+=clamp(e->freq*inc[i],0,.45f);if(e->phase[i]>=1)e->phase[i]-=1;unsigned w=(unsigned)p[i*6+1];x+=(w==3?(e->phase[i]<pwm[i]?1:-1):fe_wave(w,e->phase[i]))*mix[i];}x/=sum;
  float a=filter(&e->filter[0],x,&c[0]),b=filter(&e->filter[1],p[ME_ROUTE]?x:a,&c[1]);float y=p[ME_ROUTE]?(c[0].on&&c[1].on?(a+b)*.5f:c[0].on?a:c[1].on?b:x):b;
  y=clamp(y*e->smooth*p[ME_LEVEL]*.125f,-.5f,.5f);int32_t q=(int32_t)(y*32768);out[2*k]=out[2*k+1]=q;
  e->active=e->down||e->env[0].stage||e->smooth>.00001f;
 }
}
