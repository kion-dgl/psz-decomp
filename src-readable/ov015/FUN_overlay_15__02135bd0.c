// FUN_overlay_15__02135bd0 - readable. matched: src/ov015/FUN_overlay_15__02135bd0.c
/* Pop the most recent element from a ring queue under IRQ mask. */
#define OV_SELF_02135BD0
#include "psz_ov015_b.h"

void *WifiPlayB_RingQueuePop(struct WifiPlayB_02135BD0_Q_ov15_35bd0 *p) {
    void *value=0;
    unsigned int mask=OS_DisableIrqMask(1);
    if(p->head!=p->tail) {
        p->tail=FX_ModS32(p->tail+p->cap-1, p->cap);
        value=p->buf[p->tail];
    }
    OS_EnableIrqMask(mask);
    return value;
}
