// FUN_overlay_15__02124cb0 - readable. matched: src/ov015/FUN_overlay_15__02124cb0.c
/* Create the animated busy-indicator sprite and update task. */
#define OV_SELF_02124CB0
#define OV015A_V_WIFIPLAYB_SPRITEGETCELLBASE_1
#include "psz_ov015_a.h"

void WifiPlayA_BusyIconCreate(int idx) {
    unsigned int *obj;

    g_WifiPlayA_BusyIconState = (struct WifiPlayA_S0213e784_02124CB0 *)WifiPlayB_HeapAlloc(0xc, 4);
    g_WifiPlayA_BusyIconState->idx = idx;
    g_WifiPlayA_BusyIconState->obj = WifiPlayB_SpriteGetCellBase(0, 0x47);
    *(OV_PTR(unsigned short *, g_WifiPlayA_BusyIconState->obj) + 2) = (*(OV_PTR(unsigned short *, g_WifiPlayA_BusyIconState->obj) + 2) & ~0xc00) | 0x400;
    obj = g_WifiPlayA_BusyIconState->obj;
    obj[0] &= ~0xc00;
    *(OV_PTR(unsigned short *, obj) + 2) = (*(OV_PTR(unsigned short *, obj) + 2) & ~0xf000) | (g_WifiPlayA_BusyIconAnimTable[idx] << 12);
    g_WifiPlayA_BusyIconState->obj[0] = (g_WifiPlayA_BusyIconState->obj[0] & 0xfe00ff00) | 0x00e6008b;
    g_WifiPlayA_BusyIconState->task = WifiPlayB_TaskCreate(1, WifiPlayA_BusyIconTick, 0, 0x78);
}
