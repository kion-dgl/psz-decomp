// FUN_overlay_15__02136e60 - readable. matched: src/ov015/FUN_overlay_15__02136e60.c
/* Hide an OAM slot entry and push it back onto its screen OAM slot pool. */
#define OV_SELF_02136E60
#include "psz_ov015_b.h"

void WifiPlayB_FreeOamSlot(unsigned *event){
    char *base;
    unsigned index=0;
    *event=(*event&0xc1fffcff)|0x200;
    base=g_WifiPlayB_OamSlotPool;
    if(OV_U32(event)>=OV_U32((base+1024)))index=1;
    WifiPlayB_RingQueuePush(*OV015B_VPPTR((base+2048+4*index)),OV_U32(event));
}
