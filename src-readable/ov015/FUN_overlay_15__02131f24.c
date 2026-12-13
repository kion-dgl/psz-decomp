// FUN_overlay_15__02131f24 - readable. matched: src/ov015/FUN_overlay_15__02131f24.c
/* Clear a single NVRAM connection slot to empty (0xff) and flush to flash. */
#define OV_SELF_02131F24
#include "psz_ov015_b.h"

void WifiPlayB_EraseProfileSlot(unsigned int index) {
    unsigned int offset = index << 8;
    unsigned char *base = g_WifiPlayB_NvramCtx;
    AT1_MI_CpuFill8(base + offset, 0, 239);
    (base + offset)[231] = 0xff;
    WifiPlayB_FlushNvramSlot(index);
}
