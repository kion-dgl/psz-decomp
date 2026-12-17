// FUN_overlay_15__02135b60 - readable. matched: src/ov015/FUN_overlay_15__02135b60.c
/* Allocate a ring queue pre-filled with evenly strided pool element pointers. */
#define OV_SELF_02135B60
#include "psz_ov015_b.h"

void *WifiPlayB_CreatePoolQueue(int count, char *start, int stride) {
    unsigned int *queue = WifiPlayB_CreateRingQueue(count);
    int i;
    for (i = 0; i < count; i++) {
        queue[i + 1] = OV_U32(start);
        start += stride;
    }
    (OV_U8PTR(queue))[3] = OV_U8(count);
    return queue;
}
