#include "dcc_route.h"
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#define COMPONENT 0x0010u
typedef struct{DccRoute route;unsigned fresh,current_empty;} Relay;
static uint32_t st_rejected,st_dirty,st_applied,st_last_id,st_active;
static int seen_marked,shared_seen;static unsigned marks,publishes,events;
static void mark_seen(int n){shared_seen=n;marks++;}
static void publish(const DccRoute*r){(void)r;publishes++;}
static uint32_t dcc_stage_ms(void){return 1;}
static void dcc_stage_event(const char*p,uint32_t t,const char*m,int a,uint32_t n){(void)p;(void)t;(void)m;(void)a;(void)n;events++;}
static void stage_flush(void){}
/* PRODUCTION_FUNCTION */
int main(void){Relay r;DccMessage m;uint8_t frame[]={0x40,0x40,0,11,0x52,1,0,5,0,1,1};uint8_t other[]={0x40,0x40,0,17,0x52,1,0,6,0,0,0,9,0,5,0,1,1};unsigned checks=0,failures=0;
#define CHECK(x,s)do{checks++;if(!(x)){failures++;printf("FAIL: %s\n",s);}}while(0)
memset(&r,0,sizeof(r));dcc_route_init(&r.route);CHECK(dcc_decode(frame,sizeof(frame),&m)==DCC_OK,"fixture decoded");received(&r,&m);CHECK(shared_seen==1&&publishes==1,"first accepted update marked");shared_seen=0;received(&r,&m);CHECK(shared_seen==1&&marks==2,"cleared marker repaired without restarting relay");CHECK(events==1,"first-message log remains once");shared_seen=0;CHECK(dcc_decode(other,sizeof(other),&m)==DCC_OK,"foreign fixture decoded");received(&r,&m);CHECK(shared_seen==0&&marks==2&&publishes==2,"foreign component does not mark new subscription seen");printf("RGI relay rearm: %u checks, %u failures\n",checks,failures);return failures?1:0;}
