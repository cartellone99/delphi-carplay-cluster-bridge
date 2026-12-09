#ifndef DCC_RGI_ONLY_H
#define DCC_RGI_ONLY_H
#include <stdint.h>
#include <stddef.h>

enum DccRgiOnlyAction { DCC_RGI_ONLY_NONE=0, DCC_RGI_ONLY_START, DCC_RGI_ONLY_STOP };
typedef struct {
    int enabled, ready, seen, killed;
} DccRgiOnlyInput;
typedef struct {
    int enabled, ready, subscribed;
    unsigned attempts;
    uint32_t last_ms;
} DccRgiOnly;
void dcc_rgi_only_init(DccRgiOnly *state);
/* No threads, files, AirPlay calls or video dependencies. The caller must clear
 * and read back the old seen marker before enabling a new subscription. */
enum DccRgiOnlyAction dcc_rgi_only_step(DccRgiOnly *state,
    const DccRgiOnlyInput *input,uint32_t now_ms);
void dcc_rgi_only_sent(DccRgiOnly *state,enum DccRgiOnlyAction action,int success);
/* Minimal stock-compatible 12-byte start/stop frame, component 0x0010. */
int dcc_rgi_only_frame(enum DccRgiOnlyAction action,uint8_t *out,size_t cap);
#endif
