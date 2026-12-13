/* SPDX-License-Identifier: GPL-3.0-only */
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include "runtime.h"
#include "presets.h"
static double energy(void){double x=0;for(unsigned b=0;b<100;b++){af_render(256);float*p=af_output();for(unsigned i=0;i<512;i++){assert(isfinite(p[i]));assert(fabsf(p[i])<=.751f);x+=p[i]*p[i];}}return x;}
static void press(unsigned b){af_button(b,1,0);af_button(b,0,0);}
static unsigned cycles(void){unsigned crossings=0;float previous=0;for(unsigned b=0;b<172;b++){af_render(256);float*p=af_output();for(unsigned k=0;k<256;k++){if(previous<=0&&p[k*2]>0)crossings++;previous=p[k*2];}}return crossings;}
#include "patch_banks_test.h"
static void genre_test(void){
 unsigned hashes[48];
 for(unsigned p=0;p<64;p++){
  af_init();vf_set_setting(0,113);vf_set_step(127,61);af_patch_load(p);
  assert(!af_control_get(4));
  if(p<16){assert(!fp_sequence(p));assert(vf_setting(0)==113&&vf_step(127)==61);continue;}
  const uint8_t*s=fp_sequence(p);assert(s&&af_patch_factory_sequence(p));
  assert(vf_setting(0)==fp_tempo(p));unsigned h=2166136261u,notes=0;
  for(unsigned i=0;i<128;i++){assert(vf_step(i)==s[i]&&s[i]<=128);notes+=s[i]!=0;h=(h^s[i])*16777619u;}
  assert(notes>4);for(unsigned j=0;j<p-16;j++)assert(h!=hashes[j]);hashes[p-16]=h;
  for(unsigned i=0;i<FE_COUNT;i++)assert(isfinite(vf_get(i))&&vf_get(i)>=me_params[i].lo&&vf_get(i)<=me_params[i].hi);
  press(AC_PLAY);assert(af_control_get(4));assert(energy()>0);af_patch_load(p);assert(af_control_get(4));
 }
}
int main(void){patch_banks_test();genre_test();
 af_init();assert(energy()==0);af_key(60,100);assert(energy()>0);af_key(67,100);assert(af_voice_count()==1);af_key(67,0);assert(energy()>0);af_key(60,0);for(unsigned i=0;i<500;i++)af_render(256);assert(af_voice_count()==0);
 af_init();vf_set_setting(1,1);af_key(60,100);af_key(60,0);assert(energy()>0);assert(af_voice_count()==1);vf_set_setting(1,0);for(unsigned i=0;i<500;i++)af_render(256);assert(af_voice_count()==0);
 fe_engine e;fe_init(&e);fe_on(&e,1,60);int32_t q[64];for(unsigned p=0;p<FE_COUNT;p++){assert(!fe_set(&e,p,NAN));assert(!fe_set(&e,p,INFINITY));for(unsigned end=0;end<2;end++){assert(fe_set(&e,p,end?me_params[p].hi:me_params[p].lo));for(unsigned b=0;b<100;b++){fe_render(&e,q,32);for(unsigned i=0;i<64;i++)assert(q[i]>=-16384&&q[i]<=16384);}}fe_set(&e,p,me_params[p].initial);}
 for(unsigned p=0;p<FP_COUNT;p++){fp_load(&e,p);fe_on(&e,1,48);long long sum=0;for(unsigned b=0;b<3000;b++){fe_render(&e,q,32);for(unsigned i=0;i<64;i++){assert(q[i]>=-16384&&q[i]<=16384);sum+=(long long)q[i]*q[i];}}assert(sum>0);}
 af_init();for(unsigned i=0;i<128;i++)vf_set_step(i,49+i%12);press(AC_PLAY);assert(af_control_get(4));energy();assert(af_control_get(5)>0);assert(vf_set_step(12,70));assert(vf_step(12)==70);assert(af_control_get(4));assert(af_button_lights()&(1u<<16));
 press(AC_PARA);af_encoder(4,-3);assert(vf_get(4)<me_params[4].initial);af_button(AC_SHIFT,1,0);af_pad(4,1);af_pad(4,0);af_button(AC_SHIFT,0,0);assert(af_control_get(8)==1);float amp=vf_get(ME_ENV+1);af_fader(0,20);assert(vf_get(ME_ENV+1)==amp);assert(vf_get(ME_ENV+8)!=4);
 af_init();vf_set(1,0);vf_set(10,0);vf_set(16,0);vf_set(18,0);vf_set(35,0);vf_set(37,128);af_key(60,100);unsigned c=cycles();assert(c>255&&c<268);af_key(67,100);unsigned g=cycles();assert(g>385&&g<400);af_key(67,0);c=cycles();assert(c>255&&c<268);
 for(unsigned b=0;b<AC_BUTTON_COUNT;b++){press(b);for(unsigned n=0;n<12;n++){press(AC_RIGHT);af_draw();assert(ac_display_count()<=64);}}
 /* Global MIDI page (Overload moves to page 5): send channel, MIDI CLOCK, TRANSPORT. */
 {static int32_t q[64];af_midi(0xFC,0,0);while(af_control_get(0)!=V_GLOBAL)press(AC_GLOBE);press(AC_LEFT);assert(af_control_get(6)==5);press(AC_LEFT);assert(af_control_get(6)==4);af_draw();assert(ac_display_count()>11&&ac_display_count()<=64);press(AC_LEFT);assert(af_control_get(6)==3);af_draw();assert(ac_display_count()<=64);
  assert(af_midi_channel()==0);af_encoder(0,20);assert(af_midi_channel()==15);af_encoder(0,-20);assert(af_midi_channel()==0);
  if(af_control_get(4))press(AC_PLAY);
  af_midi(0xFA,0,0);assert(af_control_get(4)==0);
  af_encoder(2,1);af_midi(0xFA,0,0);assert(af_control_get(4)==1&&af_control_get(5)==0);af_midi(0xFC,0,0);assert(af_control_get(4)==0);
  af_encoder(1,1);af_draw();assert(ac_display_count()<=64);
  af_midi(0xFA,0,0);for(unsigned b=0;b<3000;b++)af_render_q15(q,32);assert(af_control_get(4)==1&&af_control_get(5)==0);
  af_midi(0xF8,0,0);for(unsigned b=0;b<29;b++)af_render_q15(q,32);assert(af_control_get(5)==0);
  for(unsigned t=0;t<5;t++){af_midi(0xF8,0,0);for(unsigned b=0;b<29;b++)af_render_q15(q,32);}assert(af_control_get(5)==0);
  af_midi(0xF8,0,0);for(unsigned b=0;b<29;b++)af_render_q15(q,32);assert(af_control_get(5)==1);
  for(unsigned t=0;t<24;t++){af_midi(0xF8,0,0);for(unsigned b=0;b<29;b++)af_render_q15(q,32);}
  assert(af_control_get(5)==5);assert(vf_setting(0)>=118&&vf_setting(0)<=120);
  af_midi(0xFC,0,0);assert(af_control_get(4)==0);af_midi(0xFB,0,0);assert(af_control_get(4)==1&&af_control_get(5)==5);
  af_midi(0xFC,0,0);af_encoder(1,-1);af_encoder(2,-1);vf_set_setting(0,120);}
 puts("MonoMI engine, held-note, bounds, preset, sequencing and control checks passed");return 0;
}
