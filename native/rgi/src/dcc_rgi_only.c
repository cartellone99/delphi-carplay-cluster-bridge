#include "dcc_rgi_only.h"
#include <string.h>
void dcc_rgi_only_init(DccRgiOnly *s){if(s)memset(s,0,sizeof(*s));}
enum DccRgiOnlyAction dcc_rgi_only_step(DccRgiOnly *s,const DccRgiOnlyInput *in,uint32_t now){
    int stop;
    if(!s||!in)return DCC_RGI_ONLY_NONE;
    if(in->killed){dcc_rgi_only_init(s);return DCC_RGI_ONLY_NONE;}
    if(!in->enabled){
        stop=s->enabled&&s->subscribed&&in->ready;
        dcc_rgi_only_init(s);
        return stop?DCC_RGI_ONLY_STOP:DCC_RGI_ONLY_NONE;
    }
    if(!s->enabled){dcc_rgi_only_init(s);s->enabled=1;}
    if(!in->ready){s->ready=0;s->subscribed=0;s->attempts=0;return DCC_RGI_ONLY_NONE;}
    if(!s->ready){s->ready=1;s->attempts=0;}
    if(in->seen)return DCC_RGI_ONLY_NONE;
    if(s->attempts&&(uint32_t)(now-s->last_ms)<(s->attempts<10?2000u:30000u))return DCC_RGI_ONLY_NONE;
    s->last_ms=now;if(s->attempts<1000000u)++s->attempts;
    return DCC_RGI_ONLY_START;
}
void dcc_rgi_only_sent(DccRgiOnly *s,enum DccRgiOnlyAction action,int success){
    if(s&&action==DCC_RGI_ONLY_START&&success)s->subscribed=1;
}
int dcc_rgi_only_frame(enum DccRgiOnlyAction action,uint8_t *out,size_t cap){
    static const uint8_t frame[12]={0x40,0x40,0,12,0x52,0,0,6,0,0,0,0x10};
    if(!out||cap<12||(action!=DCC_RGI_ONLY_START&&action!=DCC_RGI_ONLY_STOP))return -1;
    memcpy(out,frame,12);if(action==DCC_RGI_ONLY_STOP)out[5]=3;return 12;
}
