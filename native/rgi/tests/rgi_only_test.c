#include "dcc_rgi_only.h"
#include "dcc_rgi.h"
#include <stdio.h>
#include <string.h>
static unsigned checks,failures;
#define CHECK(x,label)do{checks++;if(!(x)){failures++;printf("FAIL: %s\n",label);}}while(0)
int main(void){DccRgiOnly s;DccRgiOnlyInput in={0,0,0,0};enum DccRgiOnlyAction a;unsigned i;uint8_t frame[12],copy[12];DccMessage m;
dcc_rgi_only_init(&s);CHECK(dcc_rgi_only_step(&s,&in,0)==DCC_RGI_ONLY_NONE,"default disabled");in.enabled=1;CHECK(dcc_rgi_only_step(&s,&in,0)==DCC_RGI_ONLY_NONE,"wait for offered Identify");in.ready=1;
a=dcc_rgi_only_step(&s,&in,500);CHECK(a==DCC_RGI_ONLY_START,"start without AirPlay permit or display");dcc_rgi_only_sent(&s,a,1);CHECK(s.subscribed,"successful send tracked");CHECK(dcc_rgi_only_step(&s,&in,2499)==DCC_RGI_ONLY_NONE,"retry interval");CHECK(dcc_rgi_only_step(&s,&in,2500)==DCC_RGI_ONLY_START,"retry at 2s");
in.seen=1;CHECK(dcc_rgi_only_step(&s,&in,99999)==DCC_RGI_ONLY_NONE,"stop retries on response");in.enabled=0;CHECK(dcc_rgi_only_step(&s,&in,100000)==DCC_RGI_ONLY_STOP,"disable sends stop once");CHECK(dcc_rgi_only_step(&s,&in,100500)==DCC_RGI_ONLY_NONE,"disabled has no repeat stop");in.enabled=1;in.seen=0;CHECK(dcc_rgi_only_step(&s,&in,101000)==DCC_RGI_ONLY_START,"reenable starts new subscription");
in.killed=1;CHECK(dcc_rgi_only_step(&s,&in,102000)==DCC_RGI_ONLY_NONE&&!s.subscribed,"kill makes no transport calls");in.killed=0;in.ready=0;CHECK(dcc_rgi_only_step(&s,&in,102500)==DCC_RGI_ONLY_NONE,"Identify revoked");
dcc_rgi_only_init(&s);in.ready=1;in.seen=0;for(i=0;i<10;i++)CHECK(dcc_rgi_only_step(&s,&in,i*2000)==DCC_RGI_ONLY_START,"ten fast retries");CHECK(dcc_rgi_only_step(&s,&in,20000)==DCC_RGI_ONLY_NONE,"backoff after ten");CHECK(dcc_rgi_only_step(&s,&in,48000)==DCC_RGI_ONLY_START,"slow retry 30s");
dcc_rgi_only_init(&s);CHECK(dcc_rgi_only_step(&s,&in,0xffffff00u)==DCC_RGI_ONLY_START,"before clock wrap");CHECK(dcc_rgi_only_step(&s,&in,0x100u)==DCC_RGI_ONLY_NONE,"clock wrap interval");CHECK(dcc_rgi_only_step(&s,&in,0x800u)==DCC_RGI_ONLY_START,"clock wrap retry");
for(i=1;i<=2;++i){CHECK(dcc_rgi_only_frame((enum DccRgiOnlyAction)i,frame,sizeof(frame))==12,"frame emitted");CHECK(dcc_decode(frame,12,&m)==DCC_OK&&m.id==(i==1?0x5200:0x5203),"real decoder accepts start/stop");CHECK(frame[10]==0&&frame[11]==0x10,"component matches Identify");}
memset(frame,0xa5,sizeof(frame));memcpy(copy,frame,sizeof(frame));CHECK(dcc_rgi_only_frame(DCC_RGI_ONLY_START,frame,11)<0&&!memcmp(frame,copy,sizeof(frame)),"small output atomic");
/* Every decision must respect the disabled/not-ready/kill guard, regardless of preceding inputs. */
for(i=0;i<10000;i++){in.enabled=(i>>0)&1;in.ready=(i>>1)&1;in.seen=(i>>2)&1;in.killed=(i>>3)&1;a=dcc_rgi_only_step(&s,&in,i*500u);CHECK(a!=DCC_RGI_ONLY_START||(in.enabled&&in.ready&&!in.killed&&!in.seen),"start never bypasses guards");dcc_rgi_only_sent(&s,a,(i&16)!=0);}
printf("RGI-only controller: %u checks, %u failures\n",checks,failures);return failures?1:0;}
