// FUN_overlay_15__02136e44 - readable. matched: src/ov015/FUN_overlay_15__02136e44.c
/* Pop an OAM buffer entry from the indexed screen OAM slot pool. */
#define OV_SELF_02136E44
#include "psz_ov015_b.h"

void *WifiPlayB_AllocOamSlot(unsigned index) {
    char *self=g_WifiPlayB_OamSlotPool;
    return WifiPlayB_RingQueuePop(*OV015B_VPPTR((self+2048+index*4)));
}
