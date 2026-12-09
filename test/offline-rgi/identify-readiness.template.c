#include "dcc_identify.h"
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#define RGI_COMPONENT 0x0010u
#define READY "ready"
#define SEEN "seen"
#define REJECT_COUNT_OFFSET 0xb0u
#define O_WRONLY 1
#define O_CREAT 2
#define O_TRUNC 4
static char ready[32],seen[32];static int stock_result,blob_result,relay_result,killed,relay_started,stock_saw_reset;
static void dcc_guard_put(const char*path,const char*text){strcpy(!strcmp(path,READY)?ready:seen,text);}
static int fake_stock(void*d,void*p){(void)d;(void)p;stock_saw_reset=!strcmp(ready,"pending\n")&&!strcmp(seen,"0\n");return stock_result;}
static int fake_blob(void*d,void*p,unsigned a,const void*b,unsigned n){(void)d;(void)p;(void)a;(void)b;(void)n;return blob_result;}
static int (*stock_gps_builder)(void*,void*)=fake_stock;
static int (*packet_add_blob)(void*,void*,unsigned,const void*,unsigned)=fake_blob;
static int dcc_guard_killed(void){return killed;}
static int dcc_relay_start(void){return relay_result;}
static int open(const char*p,int flags,...){(void)flags;return !strcmp(p,READY)?0:1;}
static int write(int fd,const void*data,size_t n){char*o=fd?seen:ready;memcpy(o,data,n);o[n]=0;return(int)n;}
static int close(int fd){(void)fd;return 0;}
static void note(const char*t){(void)t;}
static void note_count(const char*t,uint32_t n){(void)t;(void)n;}
static uint32_t dcc_stage_ms(void){return 1;}
static void dcc_stage_event(const char*p,uint32_t t,const char*s,int v,uint32_t n){(void)p;(void)t;(void)s;(void)v;(void)n;}
static void dcc_guard_end(const char*p){(void)p;}
/* PRODUCTION_FUNCTION */
static unsigned checks,failures;
#define CHECK(x,label)do{checks++;if(!(x)){failures++;printf("FAIL case %u: %s\n",scenario,label);}}while(0)
int main(void){unsigned scenario;uint32_t device[64];for(scenario=0;scenario<6;++scenario){int result;memset(device,0,sizeof(device));strcpy(ready,"offered\n");strcpy(seen,"1\n");stock_result=blob_result=relay_result=killed=relay_started=stock_saw_reset=0;
if(scenario==0)stock_result=-5;if(scenario==1)blob_result=-1;if(scenario==2)relay_result=-1;if(scenario==3)killed=1;if(scenario==4)device[REJECT_COUNT_OFFSET/4]=1;
result=add_route_component(device,NULL);
CHECK(stock_saw_reset,"old offer/seen cleared BEFORE stock Identify builder");CHECK(!strcmp(seen,"0\n"),"new identification can request RGI again");
if(scenario==0)CHECK(result==-5&&!strcmp(ready,"pending\n"),"stock error keeps sender disabled");
else if(scenario==1)CHECK(!strcmp(ready,"pending\n"),"local component error keeps sender disabled");
else if(scenario<5)CHECK(!strcmp(ready,"omitted\n"),"omitted component cannot remain offered");
else CHECK(!strcmp(ready,"offered\n")&&relay_started,"success offers only after component built");}
printf("Identify readiness: %u checks, %u failures\n",checks,failures);return failures?1:0;}
