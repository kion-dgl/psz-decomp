// FUN_overlay_15__02131bb4 - readable. matched: src/ov015/FUN_overlay_15__02131bb4.c
/* Load NVRAM connection slot into the active working profile and derive flags. */
#define OV_SELF_02131BB4
#include "psz_ov015_b.h"

void WifiPlayB_LoadProfileSlot(unsigned profile) {
    struct WifiPlayB_02131BB4_Global *g = g_WifiPlayB_NvramCtx;
    g->active = g->slots[profile].e;
    g->profile = OV_U8(profile);
    if (CRT_MemCmp(g->slots[profile].e.raw + 192, g_WifiPlayB_ZeroIpv4Bytes, 4))
        g_WifiPlayB_NvramCtx->flag1 = 0;
    else
        g_WifiPlayB_NvramCtx->flag1 = 1;
    if (CRT_MemCmp(g->slots[profile].e.raw + 200, g_WifiPlayB_ZeroIpv4Bytes, 4) ||
        CRT_MemCmp(g->slots[profile].e.raw + 204, g_WifiPlayB_ZeroIpv4Bytes, 4))
        g_WifiPlayB_NvramCtx->flag2 = 0;
    else
        g_WifiPlayB_NvramCtx->flag2 = 1;
    DwcNet_PrefixLenToMask(g->slots[profile].e.raw[0xd0], g_WifiPlayB_NvramCtx->field_4f0);
}
