#include "dcc_log.h"
#include "dcc_route.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static unsigned checks;
#define CHECK(x) do{++checks;if(!(x)){fprintf(stderr,"FAIL line %d: %s\n",__LINE__,#x);exit(1);}}while(0)
typedef struct { DccRoute route; unsigned accepted,rejected; uint32_t revision; char snapshot[4096]; size_t bytes; } Bridge;
static void receive(void *context,const DccMessage *message){Bridge*b=context;DccResult r=dcc_route_apply(&b->route,message,0x10);if(r!=DCC_OK){b->rejected++;return;}b->accepted++;CHECK(dcc_route_snapshot_revision(&b->route,++b->revision,b->snapshot,sizeof(b->snapshot),&b->bytes)==DCC_OK);}
static void init(Bridge*b){memset(b,0,sizeof(*b));dcc_route_init(&b->route);}
static void w16(unsigned char*b,unsigned x){b[0]=(unsigned char)(x>>8);b[1]=(unsigned char)x;}
static size_t begin(unsigned char*b,unsigned id){b[0]=b[1]=0x40;w16(b+4,id);return 6;}
static void add(unsigned char*b,size_t*n,unsigned id,const void*v,size_t len){w16(b+*n,(unsigned)len+4);w16(b+*n+2,id);memcpy(b+*n+4,v,len);*n+=len+4;}
static size_t log_frame(char*out,unsigned char*b,size_t n){static const char hex[]="0123456789abcdef";size_t i,p=0;w16(b+2,(unsigned)n);memcpy(out,"noise CTRL[",11);p=11;for(i=0;i<n;++i){out[p++]=hex[b[i]>>4];out[p++]=hex[b[i]&15];out[p++]=' ';}out[p++]=']';return p;}
static void save(const char*dir,const char*name,const char*data,size_t bytes){char path[1024];FILE*f;CHECK(snprintf(path,sizeof(path),"%s/%s",dir,name)>0);f=fopen(path,"wb");CHECK(f!=NULL);CHECK(fwrite(data,1,bytes,f)==bytes);CHECK(fclose(f)==0);}
int main(int argc,char**argv){unsigned char raw[256],type=2,index[2]={0,7},angle[2]={0,90},active=1,dist[4]={0,0,1,244};char logs[2048],one[1024];size_t n,p=0,len,split,count;Bridge b,copy;DccLogReader reader;unsigned i;const char*dir=argc>1?argv[1]:".";
n=begin(raw,0x5202);add(raw,&n,1,index,2);add(raw,&n,3,&type,1);add(raw,&n,11,angle,2);len=log_frame(logs,raw,n);p+=len;
n=begin(raw,0x5201);add(raw,&n,1,&active,1);add(raw,&n,3,"Via Roma",8);add(raw,&n,10,dist,4);add(raw,&n,13,index,2);p+=log_frame(logs+p,raw,n);
for(split=0;split<=p;++split){init(&b);dcc_log_init(&reader);CHECK(dcc_log_feed(&reader,logs,split,receive,&b,&count)==DCC_OK);CHECK(dcc_log_feed(&reader,logs+split,p-split,receive,&b,&count)==DCC_OK);CHECK(b.accepted==2&&b.rejected==0&&b.route.active&&b.route.distance_m==500);CHECK(dcc_route_current_maneuver(&b.route)->type==2);CHECK(b.bytes<sizeof(b.snapshot));b.snapshot[b.bytes]=0;CHECK(strstr(b.snapshot,"revision=2\n")&&strstr(b.snapshot,"street=Via Roma\n"));}
/* An unchanged route still has a distinct producer heartbeat. */
for(i=0;i<9;++i){char name[32];CHECK(dcc_route_snapshot_revision(&b.route,i,b.snapshot,sizeof(b.snapshot),&b.bytes)==DCC_OK);sprintf(name,"fresh%u.state",i);save(dir,name,b.snapshot,b.bytes);}
/* Legacy readers ignore the additive revision field; maximum/wrapped counters stay representable. */
CHECK(dcc_route_snapshot_revision(&b.route,UINT32_MAX,b.snapshot,sizeof(b.snapshot)-1,&b.bytes)==DCC_OK);b.snapshot[b.bytes]=0;CHECK(strstr(b.snapshot,"revision=4294967295\n")!=NULL);
{char out[16],before[16];size_t written=123;memset(out,0xa5,sizeof(out));memcpy(before,out,sizeof(out));CHECK(dcc_route_snapshot_revision(&b.route,3,out,sizeof(out),&written)==DCC_LIMIT);CHECK(written==123&&!memcmp(out,before,sizeof(out)));}
copy=b;n=begin(raw,0x5201);add(raw,&n,0,(unsigned char[]){0,9},2);add(raw,&n,10,(unsigned char[]){0,0,0,0},4);len=log_frame(one,raw,n);dcc_log_init(&reader);CHECK(dcc_log_feed(&reader,one,len,receive,&b,&count)==DCC_OK);CHECK(b.rejected==copy.rejected+1&&b.revision==copy.revision&&!memcmp(&b.route,&copy.route,sizeof(b.route)));
/* Distance zero must survive the transport and snapshot boundary. */
n=begin(raw,0x5201);add(raw,&n,10,(unsigned char[]){0,0,0,0},4);len=log_frame(one,raw,n);CHECK(dcc_log_feed(&reader,one,len,receive,&b,&count)==DCC_OK);CHECK(b.route.distance_m==0);save(dir,"zero.state",b.snapshot,b.bytes);
n=begin(raw,0x5201);active=0;add(raw,&n,1,&active,1);len=log_frame(one,raw,n);CHECK(dcc_log_feed(&reader,one,len,receive,&b,&count)==DCC_OK);CHECK(!b.route.active&&dcc_route_current_maneuver(&b.route)==NULL);save(dir,"stop.state",b.snapshot,b.bytes);
printf("RGI log -> decoder -> route -> revision snapshot: %u checks, 0 failures; %u split positions\n",checks,(unsigned)(p+1));return 0;}
