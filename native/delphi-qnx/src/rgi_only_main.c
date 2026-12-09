/* Standalone QNX process. No preload, AirPlay hooks, stream 111 or video code.
 * Source candidate: requires a real QNX toolchain and bench validation. */
#include "dcc_qnx.h"
#include "dcc_guard.h"
#include "dcc_rgi_only.h"
#define SETTING "/persistence/mst2-eu-rgi-enabled"
#define READY "/dev/shmem/mst2-eu-rgi-ready"
#define SEEN "/dev/shmem/mst2-eu-rgi-seen"
#define NOSEND "/dev/shmem/mst2-eu-rgi-nosend"
#define CLIENT "libiap2client.so.1"
#define DEVICE "/dev/ipod0"
typedef struct {void *(*connect)(const char*,int);int (*send)(void*,const void*,unsigned);int (*disconnect)(void*);} Ops;
static int value(const char *file,const char *expected){
    char b[16];size_t n=strlen(expected);int fd=open(file,O_RDONLY),got;
    if(fd<0)return 0;got=read(fd,b,sizeof(b));close(fd);
    return got==(int)n&&!memcmp(b,expected,n);
}
static int reset_seen(void){
    int ok,fd=open(SEEN,O_WRONLY|O_CREAT|O_TRUNC,0666);
    if(fd<0)return 0;ok=write(fd,"0\n",2)==2;close(fd);
    return ok&&value(SEEN,"0\n");
}
static int blocked(void){int fd=open(NOSEND,O_RDONLY);if(fd<0)return 0;close(fd);return 1;}
static int resolve(Ops *ops){
    void *lib=dlopen(CLIENT,RTLD_LAZY);if(!lib)return 0;
    ops->connect=(void *(*)(const char*,int))dlsym(lib,"iap2_connect");
    ops->send=(int (*)(void*,const void*,unsigned))dlsym(lib,"iap2_raw_msg_send");
    ops->disconnect=(int (*)(void*))dlsym(lib,"iap2_disconnect");
    return ops->connect&&ops->send&&ops->disconnect;
}
static int transmit(const Ops *ops,enum DccRgiOnlyAction action){
    uint8_t frame[12];void *client;int result;
    if(dcc_rgi_only_frame(action,frame,sizeof(frame))!=12)return 0;
    client=ops->connect(DEVICE,0);if(!client)return 0;
    result=ops->send(client,frame,sizeof(frame));ops->disconnect(client);
    /* The real MsgSendv API returns 0 for success, not the frame length. */
    return result>=0;
}
int main(void){
    DccRgiOnly state;Ops ops;uint32_t now=0;int bound=0,armed=0;
    dcc_rgi_only_init(&state);memset(&ops,0,sizeof(ops));
    if(!dcc_guard_start("rgionly"))return 1;
    dcc_guard_end("rgionly"); /* no constructor or memory patch in this process */
    for(;;){
        DccRgiOnlyInput in;enum DccRgiOnlyAction action;
        in.killed=dcc_guard_killed()||blocked();
        in.enabled=value(SETTING,"1\n");in.ready=value(READY,"offered\n");
        if(!in.enabled||!in.ready||in.killed)armed=0;
        if(in.enabled&&in.ready&&!in.killed&&!armed){
            if(reset_seen())armed=1;else in.enabled=0; /* no stale seen/offered bypass */
        }
        in.seen=value(SEEN,"1\n");
        if(in.enabled&&in.ready&&!in.killed&&!bound){
            if(!resolve(&ops)){dcc_guard_note("rgionly","client API unavailable; sender exits without hooks");return 2;}bound=1;
        }
        action=dcc_rgi_only_step(&state,&in,now);
        if(action!=DCC_RGI_ONLY_NONE&&bound){
            int ok=transmit(&ops,action);dcc_rgi_only_sent(&state,action,ok);
            dcc_guard_note("rgionly",ok?(action==DCC_RGI_ONLY_START?"RGI start sent":"RGI stop sent"):"RGI send failed");
        }
        delay(500);now+=500;
    }
    return 0;
}
