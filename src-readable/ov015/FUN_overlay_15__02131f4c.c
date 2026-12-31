// FUN_overlay_15__02131f4c - readable. matched: src/ov015/FUN_overlay_15__02131f4c.c
/* Wipe all NVRAM connection slots, preserve user ID, and flush all 4 blocks. */
#define OV_SELF_02131F4C
#include "psz_ov015_b.h"

void WifiPlayB_ResetAllProfiles(void) {
    unsigned int descriptor[5];
    void *id;
    int i;
    AT1_MI_CpuFill16(0, g_WifiPlayB_NvramCtx, 0x400);
    for (i = 0; i < 3; i++)
        g_WifiPlayB_NvramCtx[i].f_e7 = 0xff;
    Upper4_DwcNvram_LoadConfigInfo(descriptor);
    id = DwcNvram_PackUserId(descriptor);
    for (i = 0; i < 2; i++)
        AT1_MI_CpuCopy8(id, g_WifiPlayB_NvramCtx[i].f_f0, 14);
    for (i = 0; i < 4; i++)
        WifiPlayB_FlushNvramSlot(i);
}
