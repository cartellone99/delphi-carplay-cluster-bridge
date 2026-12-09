#include "dcc_route.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static unsigned checks,failures;
#define CHECK(x,msg) do{++checks;if(!(x)){++failures;printf("FAIL: %s\n",msg);}}while(0)
static void w16(uint8_t*p,unsigned n){p[0]=(uint8_t)(n>>8);p[1]=(uint8_t)n;}
static size_t begin(uint8_t*b,unsigned id){b[0]=b[1]=0x40;w16(b+4,id);return 6;}
static void add(uint8_t*b,size_t*n,unsigned id,const void*p,size_t len){w16(b+*n,(unsigned)len+4);w16(b+*n+2,id);if(len)memcpy(b+*n+4,p,len);*n+=len+4;}
static DccResult apply(DccRoute*r,uint8_t*b,size_t n){DccMessage m;DccResult x;w16(b+2,(unsigned)n);x=dcc_decode(b,n,&m);return x?x:dcc_route_apply(r,&m,0x10);}
static void addressing(void){uint8_t b[256],ids[12],state=1;DccRoute r,before;unsigned count,pos,i;size_t n;
for(count=1;count<=6;++count)for(pos=0;pos<count;++pos){for(i=0;i<count;++i)w16(ids+2*i,i==pos?0x10:0x100+i);dcc_route_init(&r);n=begin(b,0x5201);add(b,&n,0,ids,count*2);add(b,&n,1,&state,1);CHECK(apply(&r,b,n)==DCC_OK&&r.active,"component accepted at every position in address array");}
for(count=1;count<=6;++count){for(i=0;i<count;++i)w16(ids+2*i,0x100+i);dcc_route_init(&r);before=r;n=begin(b,0x5201);add(b,&n,0,ids,count*2);add(b,&n,1,&state,1);CHECK(apply(&r,b,n)==DCC_UNSUPPORTED&&!memcmp(&r,&before,sizeof(r)),"foreign address list ignored atomically");}
dcc_route_init(&r);n=begin(b,0x5201);add(b,&n,1,&state,1);CHECK(apply(&r,b,n)==DCC_OK&&r.active,"unaddressed message remains broadcast");}
static void lane(uint8_t*b,size_t*n,unsigned id,unsigned status,int angle){uint8_t word[2],byte=(uint8_t)status;w16(word,id);add(b,n,0,word,2);add(b,n,1,&byte,1);w16(word,(unsigned)angle);add(b,n,2,word,2);add(b,n,3,word,2);}
static DccResult lanes(DccRoute*r,unsigned count,int grouped){uint8_t b[2048],nested[1500],index[2]={0,3};size_t n=begin(b,0x5204),p=0;unsigned i;add(b,&n,1,index,2);for(i=0;i<count;++i){lane(nested,&p,i,i%3,i%2?90:-90);if(!grouped){add(b,&n,2,nested,p);p=0;}}if(grouped)add(b,&n,2,nested,p);return apply(r,b,n);}
static void grouping(void){unsigned count,i;DccRoute grouped,separate,before;for(count=1;count<=8;++count){dcc_route_init(&grouped);dcc_route_init(&separate);CHECK(lanes(&grouped,count,1)==DCC_OK,"grouped lanes accepted");CHECK(lanes(&separate,count,0)==DCC_OK,"separate lane containers accepted");CHECK(grouped.lane_sets[0].count==count,"all lane identities retained");CHECK(!memcmp(&grouped.lane_sets[0],&separate.lane_sets[0],sizeof(DccRouteLaneSet)),"grouped and separate representations produce identical lanes");for(i=0;i<count;++i){const DccRouteLane*l=&grouped.lane_sets[0].lanes[i];CHECK(l->index==(int)i&&l->status==(int)(i%3)&&l->angle_count==1&&l->angles[0]==(i%2?90:-90)&&l->highlight==(i%2?90:-90),"lane properties do not leak across identities");}}
before=grouped;CHECK(lanes(&grouped,9,1)!=DCC_OK&&!memcmp(&grouped,&before,sizeof(grouped)),"ninth lane rejected without changing valid state");}

static void long_text(void){
static const uint8_t units[3][4]={{0xc3,0xa8,0,0},{0xe2,0x82,0xac,0},{0xf0,0x9f,0x9a,0x97}};
uint8_t b[2048],value[600],state=1;DccRoute r,before;unsigned k,i;size_t n;DccMessage m;
for(k=0;k<3;++k){unsigned width=k+2;for(i=0;i<100;++i)memcpy(value+i*width,units[k],width);
/* Make even two-byte text exceed the bounded display buffer. */
if(k==0)for(i=100;i<160;++i)memcpy(value+i*width,units[k],width);
dcc_route_init(&r);n=begin(b,0x5201);add(b,&n,1,&state,1);add(b,&n,3,value,(k==0?160:100)*width);add(b,&n,10,(uint8_t[]){0,0,0,0},4);
CHECK(apply(&r,b,n)==DCC_OK&&r.active&&r.distance_m==0,"long valid text does not discard route/distance update");
CHECK(strlen(r.road)<DCC_ROUTE_TEXT,"display text remains bounded");n=begin(b,0x5201);add(b,&n,3,r.road,strlen(r.road));w16(b+2,(unsigned)n);CHECK(dcc_decode(b,n,&m)==DCC_OK,"clipped text ends at a valid UTF-8 boundary");
}
before=r;n=begin(b,0x5201);add(b,&n,3,(uint8_t[]){0xc3,0x20},2);CHECK(apply(&r,b,n)==DCC_FIELD&&!memcmp(&r,&before,sizeof(r)),"invalid UTF-8 rejected atomically");
}

int main(void){addressing();grouping();long_text();printf("RGI robustness: %u checks, %u failures\n",checks,failures);return failures?1:0;}
