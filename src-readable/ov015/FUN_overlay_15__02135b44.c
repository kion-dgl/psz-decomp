// FUN_overlay_15__02135b44 - readable. matched: src/ov015/FUN_overlay_15__02135b44.c
/* Allocate a zeroed fixed-capacity ring queue with one sentinel slot. */
#define OV_SELF_02135B44
#include "psz_ov015_b.h"

void *WifiPlayB_CreateRingQueue(unsigned int capacity) {
    unsigned char *queue = WifiPlayB_HeapCalloc((capacity + 1) * 4 + 8, 4);
    *OV_U16PTR(queue) = capacity + 1;
    queue[2] = 0;
    queue[3] = 0;
    return queue;
}
