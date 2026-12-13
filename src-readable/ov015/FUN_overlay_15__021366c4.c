// FUN_overlay_15__021366c4 - readable. matched: src/ov015/FUN_overlay_15__021366c4.c
/* Allocate aligned memory from the WFC ExpHeap and zero-fill it. */
#define OV_SELF_021366C4
#include "psz_ov015_b.h"

void *WifiPlayB_HeapCalloc(unsigned int size, int alignment) {
    void *p=WifiPlayB_HeapAlloc(size, alignment);
    AT1_MI_CpuFill8(p, 0, size);
    return p;
}
