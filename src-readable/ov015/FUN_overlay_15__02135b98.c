// FUN_overlay_15__02135b98 - readable. matched: src/ov015/FUN_overlay_15__02135b98.c
/* Push an element onto a ring queue under IRQ mask, halting if full. */
#define OV_SELF_02135B98
#include "psz_ov015_b.h"

void WifiPlayB_RingQueuePush(struct WifiPlayB_02135B98_Q_ov15_35b98 *p, void *value) {
    unsigned int mask=OS_DisableIrqMask(1);
    int next=FX_ModS32(p->tail+1, p->cap);
    if(next==p->head)OS_Terminate();
    p->buf[p->tail]=value;
    p->tail=next;
    OS_EnableIrqMask(mask);
}
