#include <stdio.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <setjmp.h>
extern int strcmp(const char*,const char*);
extern char *strcpy(char*,const char*);
#define DCC_QNX_H
#define DCC_GUARD_H
#define O_RDONLY 0
#define O_WRONLY 1
#define O_CREAT 2
#define O_TRUNC 4
#define RTLD_LAZY 1
static jmp_buf finish;
static char setting[32],ready[32],seen[32];static int setting_exists,fail_reset,fail_resolve,fail_connect,fail_send,killed;
static unsigned tick,limit,start_calls,stop_calls,connect_calls,disconnect_calls,resets,bad_paths;static int toggle;
static int mock_open(const char*p,int flags,...){if(!strcmp(p,"/persistence/mst2-eu-rgi-enabled"))return setting_exists?1:-1;if(!strcmp(p,"/dev/shmem/mst2-eu-rgi-ready"))return 2;if(!strcmp(p,"/dev/shmem/mst2-eu-rgi-seen")){if(flags&O_TRUNC)seen[0]=0;return 3;}if(!strcmp(p,"/dev/shmem/mst2-eu-rgi-nosend"))return -1;bad_paths++;return -1;}
static int mock_close(int f){(void)f;return 0;}
static int mock_read(int f,void*b,size_t n){const char*p=f==1?setting:f==2?ready:seen;size_t len=strlen(p);if(len>n)len=n;memcpy(b,p,len);return(int)len;}
static int mock_write(int f,const void*b,size_t n){if(f!=3){bad_paths++;return -1;}resets++;if(fail_reset)return -1;memcpy(seen,b,n);seen[n]=0;return(int)n;}
static int fake_token;
static void* fake_connect(const char*p,int flags){connect_calls++;if(strcmp(p,"/dev/ipod0")||flags)bad_paths++;return fail_connect?NULL:&fake_token;}
static int fake_send(void*c,const void*b,unsigned n){const uint8_t*f=b;(void)c;if(n!=12||f[0]!=0x40||f[1]!=0x40||f[10]!=0||f[11]!=0x10)bad_paths++;if(f[5]==0){start_calls++;if(!fail_send)strcpy(seen,"1\n");}else if(f[5]==3)stop_calls++;else bad_paths++;return fail_send?-1:0;}
static int fake_disconnect(void*c){(void)c;disconnect_calls++;return 0;}
static void* mock_dlopen(const char*p,int flags){(void)flags;if(strcmp(p,"libiap2client.so.1"))bad_paths++;return fail_resolve?NULL:&fake_token;}
static void* mock_dlsym(void*h,const char*s){(void)h;if(!strcmp(s,"iap2_connect"))return(void*)fake_connect;if(!strcmp(s,"iap2_raw_msg_send"))return(void*)fake_send;if(!strcmp(s,"iap2_disconnect"))return(void*)fake_disconnect;bad_paths++;return NULL;}
static int mock_delay(unsigned n){if(n!=500)bad_paths++;tick++;if(toggle){if(tick==2)strcpy(setting,"0\n");if(tick==4)strcpy(setting,"1\n");if(tick==6)killed=1;}if(tick>=limit)longjmp(finish,1);return 0;}
static int dcc_guard_start(const char*p){(void)p;return 1;}static void dcc_guard_end(const char*p){(void)p;}static int dcc_guard_killed(void){return killed;}static void dcc_guard_note(const char*p,const char*t){(void)p;(void)t;}
#define open mock_open
#define close mock_close
#define read mock_read
#define write mock_write
#define dlopen mock_dlopen
#define dlsym mock_dlsym
#define delay mock_delay
#define main production_main
#include "../../native/delphi-qnx/src/rgi_only_main.c"
#undef main
static unsigned checks,failures;
#define CHECK(x,s)do{checks++;if(!(x)){failures++;printf("FAIL case %u: %s\n",scenario,s);}}while(0)
int main(void){unsigned scenario;for(scenario=0;scenario<8;scenario++){int result=-99;strcpy(setting,"1\n");strcpy(ready,"offered\n");strcpy(seen,"1\n");setting_exists=1;fail_reset=fail_resolve=fail_connect=fail_send=killed=0;tick=start_calls=stop_calls=connect_calls=disconnect_calls=resets=bad_paths=0;limit=8;toggle=0;
if(scenario==0)toggle=1;if(scenario==1)setting_exists=0;if(scenario==2)strcpy(setting,"1junk\n");if(scenario==3)strcpy(ready,"omitted\n");if(scenario==4)fail_reset=1;if(scenario==5)fail_resolve=1;if(scenario==6)fail_connect=1;if(scenario==7){fail_send=1;toggle=1;}
if(setjmp(finish)==0)result=production_main();
CHECK(bad_paths==0,"only RGI paths, client symbols and frames used");CHECK(disconnect_calls==(fail_connect?0:connect_calls),"connected clients always closed");
if(scenario==0){CHECK(start_calls==2&&stop_calls==1,"on/off/on sends start, stop, start");CHECK(resets==2,"stale seen cleared per enable");}
if(scenario>=1&&scenario<=5)CHECK(start_calls==0&&stop_calls==0,"invalid/missing/failed guard cannot send");
if(scenario==5)CHECK(result==2,"missing API exits with diagnostic failure");
if(scenario==6)CHECK(connect_calls>0&&start_calls==0,"failed connect never sends");
if(scenario==7)CHECK(start_calls==2&&stop_calls==0,"failed starts do not claim a live subscription");
}printf("RGI-only process with fake OS/client: %u checks, %u failures\n",checks,failures);return failures?1:0;}

