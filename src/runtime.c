/* SPDX-License-Identifier: GPL-3.0-only */
#include "runtime.h"
#ifndef TLBX_VERSION
#define TLBX_VERSION "DEV"
#endif
#include "presets.h"
#include "patch.h"
#include "../vendor/tlbx-display/visual.h"
void af_visual_reset(void);void af_visual_capture(const int32_t*,unsigned);void af_visual_prepare(unsigned);
static fe_engine engine;
static unsigned keys[2][128],order[2][128],clock_,steps[128],mask[3];
static unsigned view,bank,modbank,envbank,page,shift,buttons,pads,playing,hold,sustain,position,elapsed,tempo=120,master=90,selected,editpad=16,global,visual,preset,loaded,dirty;
static unsigned metrics[3],profile[3],worker[3],overload[8],hw;
static int octave;
static float output[512];
static unsigned rng=0x773355,shift_used;
static const char*fxnames[7]={"DISTORTION","CHORUS","DELAY SEND","REVERB SEND","TRACK LEVEL","TRACK PAN","GLIDE"};
enum {V_ENV=8,V_PATCH=9,V_CONFIRM=10,V_G8=12,V_GRAIN=13,V_BUS=14};
static unsigned clock_wait;
#include "g8.inc"
#include "granulator.inc"
int device_valid(unsigned i,unsigned v){
 return i<68?g8_valid(i,v):gr_valid(i-68,v);
}
void device_reset(void){devices_reset();}
static unsigned rand32(void){rng^=rng<<13;rng^=rng>>17;rng^=rng<<5;return rng;}
static unsigned held(void){unsigned n=0;for(unsigned s=0;s<2;s++)for(unsigned k=0;k<128;k++)n+=keys[s][k]!=0;return n;}
static void note(unsigned owner,unsigned n){int pitch=(int)n+octave*12;fe_on(&engine,owner,pitch<0?0:pitch>127?127:(unsigned)pitch);}
static void gate(void){if(hold||sustain)return;unsigned best=0,owner=256;for(unsigned s=0;s<2;s++)for(unsigned k=0;k<128;k++)if(keys[s][k]&&order[s][k]>best){best=order[s][k];owner=s*128+k;}if(owner<256){if(!engine.down||engine.owner!=owner)note(owner,owner%128);}else if(engine.owner<256)fe_off(&engine,engine.owner);}
void af_init(void){budget=12;devices_reset();fe_init(&engine);vf_fx_init();for(unsigned s=0;s<2;s++)for(unsigned k=0;k<128;k++)keys[s][k]=order[s][k]=0;for(unsigned i=0;i<128;i++)steps[i]=0;mask[0]=mask[1]=0xffffffffu;mask[2]=0x7fffu;mask[ME_LEVEL/32]&=~(1u<<(ME_LEVEL%32));view=V_HOME;bank=modbank=envbank=page=shift=buttons=pads=playing=hold=sustain=position=elapsed=selected=global=visual=preset=loaded=dirty=clock_=0;octave=0;tempo=120;master=90;editpad=16;af_visual_reset();af_patch_reset();}
void af_reset_controls(void){shift=buttons=pads=0;editpad=16;}
void af_release(void){gr_reset();for(unsigned s=0;s<2;s++)for(unsigned k=0;k<128;k++)keys[s][k]=0;hold=sustain=playing=0;fe_release(&engine);}
void af_key(unsigned n,unsigned v){if(n>=128)return;keys[0][n]=v;if(v){order[0][n]=++clock_;note(n,n);}gate();}
/* USB MIDI device settings (Global MIDI page; not saved, defaults at power-on):
 * send CHANNEL 1-16, MIDI CLOCK (0 internal; 1 MIDI in: one sixteenth step per 6
 * incoming clock ticks, TEMPO measured per beat) and TRANSPORT (MIDI Start /
 * Continue / Stop drive the sequencer). Same behaviour as Animate. */
static unsigned midi_channel,midi_clock,midi_transport,clock_acc,clock_ticks;static uint32_t clock_now,clock_beat_at;
unsigned af_midi_channel(void){return midi_channel;}
int af_octave(void){return octave;}
static void seq_run(unsigned on,unsigned from_top){elapsed=0;fe_off(&engine,256);if(on){playing=1;if(from_top)position=0;clock_wait=midi_clock;clock_acc=0;}else playing=0;gate();}
static void realtime(unsigned st){
 if(st==0xF8u){if(!midi_clock)return;
  if(!clock_ticks)clock_beat_at=clock_now;
  if(++clock_ticks>24u){uint32_t span=clock_now-clock_beat_at;if(span){unsigned bpm=(FE_RATE*60u+span/2u)/span;if(bpm>=30u&&bpm<=300u)tempo=bpm;}clock_ticks=1;clock_beat_at=clock_now;}
  if(!playing)return;
  if(clock_wait){clock_wait=0;clock_acc=0;elapsed=0;return;}
  if((clock_acc+=4u)>=24u){clock_acc-=24u;elapsed=0;position=(position+1)%128;}
  return;}
 if(!midi_transport)return;
 if(st==0xFAu)seq_run(1,1);else if(st==0xFBu){if(!playing)seq_run(1,0);}else if(st==0xFCu&&playing)seq_run(0,0);}
void af_midi(unsigned status,unsigned n,unsigned v){if(status>=0xF8u){realtime(status);return;}if(n>=128||v>=128)return;switch(status&240){case 0x90:case 0x80:keys[1][n]=(status&240)==0x90?v:0;if(keys[1][n]){order[1][n]=++clock_;note(128+n,n);}gate();break;case 0xe0:af_wheel(0,(int)((v<<7)|n)-8192);break;case 0xb0:if(n==1)af_wheel(1,v);else if(n==64){sustain=v>=64;gate();}else if(n==120||n==123)af_release();break;}}
static void randomize(void){for(unsigned p=0;p<FE_COUNT;p++)if(mask[p/32]&(1u<<(p%32))){float v=me_params[p].lo+(me_params[p].hi-me_params[p].lo)*(rand32()&65535)/65535.f;fe_set(&engine,p,v);}dirty=1;}
static unsigned sound_index(unsigned b,unsigned k){if(b<3)return k<6?b*6+k:FE_COUNT;if(b<5)return ME_FILTER+(b-3)*8+k;if(b==5)return k<3?ME_ROUTE+k:FE_COUNT;return k<3?ME_LEVEL+k:FE_COUNT;}
static unsigned param_index(unsigned k){return view==V_SOUND?sound_index(bank,k):view==V_MOD?(k<6?ME_LFO+modbank*6+k:FE_COUNT):view==V_ENV?(k<7?ME_ENV+envbank*7+k:FE_COUNT):view==V_MASK?bank*8+k:FE_COUNT;}
static void change(unsigned p,int d){if(p>=FE_COUNT)return;const me_param*m=&me_params[p];float step=m->discrete?1:(m->hi-m->lo)/(shift?1000:100);if(p>=ME_LFO&&p<ME_LEVEL&&(p-ME_LFO)%6==2)step=shift?.01f:.1f;float v=engine.param[p]+d*step;fe_set(&engine,p,v<m->lo?m->lo:v>m->hi?m->hi:v);dirty=1;}
static void load(void){unsigned transport=playing;af_release();fp_load(&engine,preset);const uint8_t*phrase=fp_sequence(preset);if(phrase){for(unsigned i=0;i<128;i++)steps[i]=phrase[i];tempo=fp_tempo(preset);elapsed=position=0;clock_wait=midi_clock;clock_acc=0;}devices_reset();g8_factory(preset);playing=transport;loaded=preset;dirty=0;af_patch_origin(preset);}
void af_button(unsigned b,int down,unsigned ms){(void)ms;if(b>=AC_BUTTON_COUNT)return;unsigned bit=1u<<b,old=buttons&bit;if(down)buttons|=bit;else buttons&=~bit;if(b==AC_SHIFT){shift=!!down;shift_used=0;return;}if(!down||old)return;if(shift)shift_used=1;
 if(af_patch_button(&view,b,shift))return;
 if(view==V_CONFIRM&&(b==AC_PARA||b==AC_LEFT)){if(b==AC_PARA)load();view=V_PATCH;return;}
 if(b==AC_PLAY){playing=!playing;elapsed=position=0;if(!playing){fe_off(&engine,256);gate();}}
 else if(b==AC_PARA){view=shift?V_MOD:V_SOUND;bank=0;}
 else if(b==AC_GLOBE){view=shift?V_HOME:view==V_GLOBAL?V_HOME:V_GLOBAL;global=0;}
 else if(b==AC_FX)view=shift?V_G8:V_FX;else if(b==AC_SEQ)view=V_SEQUENCE;
 else if(b==AC_PATCH&&!shift){if(view==V_PATCH)view=V_CONFIRM;else{view=V_PATCH;preset=loaded;af_patch_select(loaded);}}
 else if(b==AC_REPEAT&&shift){hold=!hold;gate();}else if(b==AC_ARP&&shift)randomize();
 else if(b==AC_OCT_DOWN&&octave>-3)--octave;else if(b==AC_OCT_UP&&octave<3)++octave;
 else if(b==AC_LEFT||b==AC_RIGHT){unsigned d=b==AC_RIGHT?1:0;if(view==V_G8&&shift)g8_sel=(g8_sel+(d?16:48))%64;
 else if(view==V_FX||view==V_G8||view==V_GRAIN||view==V_BUS){
  view=d?(view==V_FX?V_G8:view==V_BUS?V_FX:view+1):(view==V_FX?V_BUS:view==V_G8?V_FX:view-1);
 }else if(view==V_SEQUENCE)page=(page+(d?1:7))%8;else if(view==V_SOUND)bank=(bank+(d?1:6))%7;else if(view==V_MASK)bank=(bank+(d?1:9))%10;else if(view==V_MOD)modbank=(modbank+(d?1:2))%3;else if(view==V_ENV)envbank=(envbank+(d?1:2))%3;else if(view==V_GLOBAL)global=(global+(d?1:5))%6;else if(view==AC_VIEW_VIS)visual=(visual+(d?1:2))%3;else if(view==V_PATCH)preset=(preset+(d?1:FP_COUNT-1))%FP_COUNT;}
 editpad=16;
}
void af_pad(unsigned p,int down){if(p>=16)return;unsigned bit=1u<<p,old=pads&bit;if(down)pads|=bit;else{pads&=~bit;if(editpad==p)editpad=16;}if(!down||old)return;if(!shift&&af_patch_pad(&view,p))return;
 if(shift){shift_used=1;if(p==1)view=V_SEQUENCE;else if(p==2){view=V_SOUND;bank=0;}else if(p==3)view=V_MIXER;else if(p==4){envbank=(envbank+1)%3;view=V_ENV;}else if(p==5){view=V_MASK;bank=0;}else if(p==7)view=V_MOD;else if(p==15)view=AC_VIEW_VIS;return;}
 if(view==V_HOME){if(p<3){view=V_SOUND;bank=p;}else if(p==4)view=V_MOD;else if(p==6)view=V_MIXER;else if(p==7)view=V_SEQUENCE;else if(p==8){view=V_PATCH;preset=loaded;af_patch_select(loaded);}else if(p==9){view=V_GLOBAL;global=0;}else if(p==10){view=V_MASK;bank=0;}else if(p==12)view=V_FX;else if(p==15)view=AC_VIEW_VIS;}
 else if(view==V_PATCH){if(!p)view=V_CONFIRM;else if(p==1)view=V_HOME;}
 else if(view==V_G8){g8_sel=(g8_sel&48)+p;g8[4+g8_sel]=g8[4+g8_sel]?0:15;dirty=1;}
 else if(view==V_CONFIRM){if(!p)load();if(p<2)view=V_PATCH;}
 else if(view==V_SEQUENCE){selected=page*16+p;steps[selected]=steps[selected]?0:49;editpad=p;}
 else if(view==V_MOD&&p<3)modbank=p;else if(view==V_ENV&&p<3)envbank=p;
}
void af_encoder(unsigned k,int d){if(af_patch_encoder(view,k,d))return;if(k>=8||!d)return;if(shift)shift_used=1;if(view==V_MASK){unsigned p=param_index(k);if(p<FE_COUNT){if(d>0)mask[p/32]|=1u<<(p%32);else mask[p/32]&=~(1u<<(p%32));}}
 else if(view==V_SOUND||view==V_MOD||view==V_ENV)change(param_index(k),d);
 else if(view==V_G8)g8_edit(k,d);
 else if(view==V_GRAIN||view==V_BUS)gr_edit((view==V_BUS?8:0)+k,d);
 else if((view==V_FX&&k<7)||(view==V_MIXER&&k<2)){unsigned p=view==V_FX?k:k?VF_PAN:VF_LEVEL;int lo=p==VF_PAN?-64:0,hi=p==VF_PAN?63:127,v=vf_fx_get(p)+d;vf_fx_set(p,v<lo?lo:v>hi?hi:v);dirty=1;}
 else if(view==V_SEQUENCE&&!k&&editpad<16){int v=(steps[selected]?steps[selected]:49)+d;steps[selected]=v<1?1:v>128?128:(unsigned)v;}
 else if(view==V_PATCH&&!k)preset=(preset+FP_COUNT+(d>0?1:FP_COUNT-1))%FP_COUNT;
 else if(view==V_GLOBAL){if(global==0&&k==3){g8[1]=d>0;dirty=1;}
 if(global==0&&k==2){
  static const unsigned options[]={8,12,16,24};
  int i=0;while(i<3&&options[i]!=budget)i++;
  budget=options[d<=-i?0:d>=3-i?3:i+d];
 }
 if(global==0&&!k){int v=(int)master+d;master=v<0?0:v>127?127:(unsigned)v;}if(global==1&&!k){int v=(int)tempo+d;tempo=v<30?30:v>300?300:(unsigned)v;}if(global==2&&!k){hold=d>0;gate();}if(global==3){if(!k){int c=(int)midi_channel+d;midi_channel=c<0?0:c>15?15:(unsigned)c;}else if(k==1&&d){midi_clock=d>0;clock_wait=clock_acc=clock_ticks=0;}else if(k==2&&d)midi_transport=d>0;}}
}
void af_fader(unsigned f,unsigned v){if(f>=4)return;if(v>127)v=127;if(view==V_SOUND||view==V_ENV){float x=v/127.f;fe_set(&engine,ME_ENV+envbank*7+1+f,f==0||f==3?128*x*x*x:128*x);dirty=1;}else if(view==V_MIXER&&!f){vf_fx_set(VF_LEVEL,v);dirty=1;}}
void af_wheel(unsigned w,int v){if(!w)engine.bend=(v<-8192?-8192:v>8191?8191:v)*(200.f/8192);else if(w==1)fe_set(&engine,ME_LFO+3,(v<0?0:v>127?127:v)/127.f);}
void af_render_q15(int32_t*out,unsigned frames){while(frames){unsigned n=frames>32?32:frames,step=FE_RATE*15/tempo;engine.tempo=(float)tempo;engine.glide=vf_fx_get(VF_GLIDE)/127.f;
 if(playing&&!clock_wait){if(!elapsed){fe_off(&engine,256);if(steps[position]&&(rand32()%10000)<(unsigned)(engine.param[ME_PROB]*100))note(256,steps[position]-1);}if(elapsed>=step/2){fe_off(&engine,256);gate();}unsigned left=elapsed<step/2?step/2-elapsed:step-elapsed;if(!midi_clock&&n>left)n=left;}
 fe_render(&engine,out,n);
 if(gr[GR_ON])gr_process(out,n);
 if(!g8[1])g8_process(out,n,step);
 vf_fx_process(out,n,tempo);
 if(g8[1])g8_process(out,n,step);
 for(unsigned i=0;i<n*2;i++)out[i]=out[i]*(int32_t)master/127;
 af_visual_capture(out,n);
 clock_now+=n;if(playing){elapsed+=n;if(midi_clock){if(elapsed>step*8)elapsed=step*8;}else if(elapsed>=step){elapsed-=step;position=(position+1)%128;}}out+=n*2;frames-=n;}}
void af_render(unsigned n){if(n>256)n=256;int32_t q[64];for(unsigned at=0;at<n;){unsigned m=n-at>32?32:n-at;af_render_q15(q,m);for(unsigned i=0;i<m*2;i++)output[at*2+i]=q[i]/32768.f;at+=m;}}
float*af_output(void){return output;}unsigned af_voice_count(void){return fe_count(&engine);}
unsigned af_control_get(unsigned i){return i==0?view:i==1?bank:i==2?page:i==3?shift:i==4?playing:i==5?position:i==6?global:i==8?envbank:i==9?modbank:0;}
const int16_t*af_visual_data(void){return tlbx_visual_data();}const uint16_t*af_visual_bins(void){return tlbx_visual_bins();}
void af_hardware_metrics(unsigned c,unsigned l){metrics[0]=c;metrics[1]=l;hw=1;}void af_hardware_profile(unsigned r,unsigned i,unsigned o){profile[0]=r;profile[1]=i;profile[2]=o;}void af_hardware_worker(unsigned a,unsigned b,unsigned c){worker[0]=a;worker[1]=b;worker[2]=c;}void af_hardware_overload(const uint32_t*v){for(unsigned i=0;i<8;i++)overload[i]=v[i];}
unsigned af_pad_lights(unsigned ms){if(view==V_G8){
 unsigned lit=0;for(unsigned j=0;j<16;j++)if(g8[4+(g8_sel&48)+j])lit|=1u<<j;
 return lit;
 }unsigned patchlights;if(af_patch_lights(view,ms,&patchlights))return patchlights;(void)ms;unsigned b=0;for(unsigned i=0;i<16;i++)if(steps[page*16+i])b|=1u<<i;return b;}unsigned af_button_lights(void){return(playing?1u<<16:0)|(shift?1u<<11:0)|(hold?1u<<7:0);}
float vf_get(unsigned p){return p<FE_COUNT?engine.param[p]:0;}int vf_set(unsigned p,float v){int ok=fe_set(&engine,p,v);if(ok)dirty=1;return ok;}
unsigned vf_step(unsigned s){return s<128?steps[s]:0;}int vf_set_step(unsigned s,unsigned v){if(s>=128||v>128)return 0;steps[s]=v;return 1;}
unsigned vf_setting(unsigned s){if(s==7)return budget;if(s>=8&&s<76)return g8[s-8];if(s>=76&&s<90)return gr[s-76];return s==0?tempo:s==1?hold:s>=2&&s<5?mask[s-2]:s==5?master:0;}
float vf_meta(unsigned p,unsigned f){if(p>=FE_COUNT)return 0;return f==0?me_params[p].lo:f==1?me_params[p].hi:f==2?(float)me_params[p].discrete:me_params[p].initial;}
const char*vf_label(unsigned p){return p<FE_COUNT?me_params[p].label:"";}
unsigned vf_knob(unsigned k){return param_index(k);}
int vf_set_setting(unsigned s,unsigned v){
 if(s==7&&(v==8||v==12||v==16||v==24)){budget=v;return 1;}
 if(s>=8&&device_valid(s-8,v)){
  if(s<76)g8[s-8]=v;else {gr[s-76]=v;if(s==76&&!v)gr_reset();}
  return 1;
 }
 if(!s&&v>=30&&v<=300){tempo=v;return 1;}if(s==1&&v<2){hold=v;gate();return 1;}if(s>=2&&s<5&&(s<4||v<=0x7fff)){mask[s-2]=v;return 1;}if(s==5&&v<=127){master=v;return 1;}return 0;}
static void row(unsigned r,const char*label,float v,float lo,float hi){char text[24];ui_fixed(text,v,v==(float)(int)v?0:2);ui_row(r,label,text,v,lo,hi);}
static void parameter_row(unsigned k,unsigned p){
 static const char*waves[5]={"SINE","TRI","SAW","PULSE","S&H"};
 static const char*filters[5]={"LAD-MORPH","LP-MORPH","HP","LADDER","BP"};
 static const char*targets[15]={"CUTOFF","RES","MORPH","ENV AMT","ENV POL","GLIDE","O1 TUNE","O2 TUNE","O3 TUNE","O1 MIX","O2 MIX","O3 MIX","O1 PWM","O2 PWM","O3 PWM"};
 const char*t=0;unsigned n=(unsigned)engine.param[p];
 if(p<18&&p%6==1)t=waves[n];
 else if(p>=ME_FILTER&&p<ME_ENV&&(p-ME_FILTER)%8==1)t=filters[n];
 else if(p>=ME_LFO&&p<ME_LEVEL&&(p-ME_LFO)%6==0)t=waves[n];
 else if(p>=ME_LFO&&p<ME_LEVEL&&(p-ME_LFO)%6==1)t=targets[n];
 else if(me_params[p].discrete&&me_params[p].hi==1)t=n?"ON":"OFF";
 else if(p==ME_ROUTE+2)t=n==0?"FILTER1":n==1?"FILTER2":"BOTH";
 if(t)ui_row(k,me_params[p].label,t,engine.param[p],me_params[p].lo,me_params[p].hi);
 else row(k,me_params[p].label,engine.param[p],me_params[p].lo,me_params[p].hi);
}
void af_draw(void){if(af_patch_draw(view,playing))return;const char*title=view==V_HOME?"MONOMI":view==V_SOUND?"SOUND":view==V_MOD?"LFO":view==V_ENV?"ENVELOPE":view==V_MASK?"RANDOM MASK":view==V_G8?"G8":view==V_GRAIN?"GRANULATOR":view==V_BUS?"GRAIN BUS":view==V_FX?"EFFECTS":view==V_MIXER?"MIXER":view==V_SEQUENCE?"SEQUENCER":view==V_PATCH?"PRESETS":view==V_CONFIRM?"CONFIRM":view==AC_VIEW_VIS?"VISUALIZER":"GLOBAL";
 static const char*sound_titles[7]={"OSC 1","OSC 2","OSC 3","FILTER 1","FILTER 2","ROUTING","OUTPUT"};if(view==V_SOUND)title=sound_titles[bank];if(view==V_MOD)title=modbank==0?"LFO 1":modbank==1?"LFO 2":"LFO 3";
 ui_begin();ui_header(title,UI_INK,-1,view==V_SEQUENCE?(int)page:-1);if(dirty)ui_text(150,3,12,UI_ORANGE,"*");
 if(shift&&!shift_used){static const char*shortcuts[8]={"GLOBE: HOME","PAD 2: SEQ","PAD 3: SOUND","PAD 4: MIXER","PAD 5: ENVELOPE","PAD 6: RAND MASK","PAD 8: MODULATION","ARP: RANDOMIZE"};for(unsigned i=0;i<8;i++)ui_text(8,UI_ROW0+i*UI_ROWH,224,UI_ORANGE,shortcuts[i]);}
 else if(view==V_HOME){static const char*menu[8]={"P1-3 OSC 1-3","P5 LFO","P7 MIX / P8 SEQ","P9 PRESETS","P10 GLOBAL","P11 MASK","P13 FX","P16 VISUALIZER"};for(unsigned i=0;i<8;i++)ui_text(8,UI_ROW0+i*UI_ROWH,224,UI_INK,menu[i]);}
 else if(view==V_SOUND||view==V_MOD||view==V_ENV||view==V_MASK){for(unsigned k=0;k<8;k++){unsigned p=param_index(k);if(p>=FE_COUNT||!me_params[p].label[0])continue;if(view==V_MASK)ui_row(k,me_params[p].label,mask[p/32]&(1u<<(p%32))?"ON":"OFF",0,0,0);else parameter_row(k,p);}ui_text(8,UI_LEGEND,224,UI_PURPLE,view==V_MASK?"SHIFT ARP: APPLY":view==V_MOD?"PADS 1-3: LFO":"FADERS: SELECTED ENV");if(view==V_SOUND||view==V_ENV)ui_text(8,UI_LEGEND2,224,UI_ORANGE,envbank==0?"AMP ADSR":envbank==1?"FILTER 1 ADSR":"FILTER 2 ADSR");}
 else if(view==V_G8){
  ui_row(0,"G8",g8[0]?"ON":"OFF",0,0,0);
  row(1,"RATE X",1u<<g8[2],1,16);row(2,"SMOOTH MS",g8[3],0,100);
  row(3,"STEP",g8_sel+1,1,64);row(4,"GAIN",g8[4+g8_sel],0,15);
  ui_text(8,124,220,UI_MUTED,g8[1]?"POST FX":"PRE FX");
  for(unsigned j=0;j<16;j++){
   unsigned s=(g8_sel&48)+j,h=1+2*g8[4+s];
   ui_rect(8+j*14,176-h,11,h,s==g8_sel?UI_ORANGE:UI_INK);
   if(g8[0]&&s==g8_head)ui_rect(8+j*14,178,11,3,UI_ORANGE);
  }
  ui_dots(166,UI_LEGEND,4,g8_sel/16);
  ui_text(8,UI_LEGEND,148,UI_MUTED,"K6: PAGE");
 }else if(view==V_GRAIN||view==V_BUS){
  for(unsigned k=0;k<8;k++){
   unsigned i=k+(view==V_BUS?8:0);
   if(i>=GR_COUNT)break;
   int scale=i==GR_SIZE?2:1,offset=i==GR_PITCH?36:0;
   if(gr_max[i]==1)ui_row(k,gr_label[i],gr[i]?"ON":"OFF",0,0,0);
   else row(k,gr_label[i],gr[i]*scale-offset,(i==GR_SIZE?8:i==GR_RATE?1:0)-offset,gr_max[i]*scale-offset);
  }
 }else if(view==V_FX||view==V_MIXER){for(unsigned k=0;k<(view==V_FX?7u:2u);k++){unsigned p=view==V_FX?k:k?VF_PAN:VF_LEVEL;row(k,fxnames[p],(float)vf_fx_get(p),p==VF_PAN?-64:0,p==VF_PAN?63:127);}}
 else if(view==V_SEQUENCE){row(0,"STEP",(float)selected+1,1,128);row(1,"NOTE+1 / 0 OFF",(float)steps[selected],0,128);ui_text(8,88,224,UI_MUTED,"HOLD PAD + K1 NOTE");ui_text(8,112,224,UI_MUTED,"ARROWS: PAGE");for(unsigned k=0;k<16;k++)ui_rect(8+k%8*28,150+k/8*20,23,14,position==page*16+k&&playing?UI_ORANGE:steps[page*16+k]?UI_PURPLE:UI_SLATE);}
 else if(view==V_PATCH||view==V_CONFIRM){ui_text(8,40,224,UI_INK,fp_names[preset]);ui_text(8,80,224,UI_ORANGE,view==V_CONFIRM?"REPLACE SOUND + FX?":"ARROWS / K1 BROWSE");ui_text(8,116,224,UI_MUTED,"PAD 1: CONFIRM");ui_text(8,142,224,UI_MUTED,"PAD 2: CANCEL");}
 else if(view==AC_VIEW_VIS){af_visual_prepare(visual);ui_plot(visual,8,40,224,164,UI_PURPLE);}
 else if(view==V_GLOBAL){if(global==0){row(0,"MASTER",master,0,127);row(1,"VOICES",af_voice_count(),0,1);row(2,"GRAIN BUDGET",budget,8,24);ui_row(3,"G8 POSITION",g8[1]?"POST FX":"PRE FX",0,0,0);row(4,"AUDIO %",hw?metrics[0]:0,0,100);row(5,"LATE BUFFERS",hw?metrics[1]:0,0,0);ui_text(8,150,224,UI_MUTED,"MONO / 44.1K / 16BIT");}else if(global==1){row(0,"TEMPO",tempo,30,300);row(1,"LENGTH",128,0,0);row(2,"HELD KEYS",held(),0,0);for(unsigned i=0;i<3;i++)row(3+i,i==0?"RENDER US":i==1?"IRQ US":"OTHER US",profile[i],0,0);}else if(global==2){ui_row(0,"HOLD",hold?"ON":"OFF",0,0,0);ui_text(8,64,224,UI_MUTED,"LAST NOTE PRIORITY");ui_text(8,88,224,UI_MUTED,"PB / LFO1 DEPTH");}else if(global==3){row(0,"MIDI CHANNEL",(float)(midi_channel+1),1,16);ui_row(1,"MIDI CLOCK",midi_clock?"MIDI IN":"INT",0,0,0);ui_row(2,"TRANSPORT",midi_transport?"ON":"OFF",0,0,0);}else if(global==4){static const char*about[11]={"TLBX-1 MONOMI","VERSION " TLBX_VERSION,"BUILD 3","ID SMK-37_985","BY MMI STUDIOS","RICHARD BAKOS","BASED ON MELODEE","LEO KUROSHITA","SMK: CHANCETHEMAKER","LICENSE GPL-3.0","TLBX.MMISTUDIOS.IO"};for(unsigned k=0;k<11;k++)ui_text(8,UI_ROW0+k*14,228,k==0?UI_ORANGE:k<4?UI_INK:UI_MUTED,about[k]);}else{static const char*n[8]={"TOTAL US","RENDER US","SCAN US","USB US","OTHER US","VOICES BEFORE","LIMIT US","SCAN IRQS"};for(unsigned i=0;i<8;i++)row(i,n[i],overload[i],0,0);}ui_dots(166,UI_LEGEND,6,global);}
 ui_rect(0,UI_FOOT-5,240,1,UI_SLATE);ui_text(8,UI_FOOT,224,UI_MUTED,shift?"SHIFT: P5 ENV / ARP RAND":hold?(playing?"HOLD PLAY":"HOLD STOP"):playing?"PLAY":"STOP");
}

#if defined(__wasm__)
/* Simulator access to the factory presets (browser preset menu). Loading behaves
 * as on the device: it replaces the sound (and a preset's sequence, if it has one). */
unsigned vf_preset_count(void){return FP_COUNT;}
const char *vf_preset_name(unsigned i){return i<FP_COUNT?fp_names[i]:"";}
int vf_preset_load(unsigned i){if(i>=FP_COUNT)return 0;preset=i;load();return 1;}
unsigned vf_preset_loaded(void){return loaded;}
#endif


int af_patch_factory_load(unsigned i){if(i>=FP_COUNT)return 0;preset=i;load();return 1;}
const char *af_patch_factory_name(unsigned i){return i<FP_COUNT?fp_names[i]:"";}

void af_patch_sound_loaded(unsigned i,int clean){loaded=i;dirty=clean?0:1;}
unsigned af_patch_sound_dirty(void){return dirty;}
unsigned af_patch_factory_sequence(unsigned i){return fp_sequence(i)!=0;}
