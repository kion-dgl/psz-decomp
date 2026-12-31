// FUN_overlay_15__02125688 - readable. matched: src/ov015/FUN_overlay_15__02125688.c
/* Create an animated status spinner sprite and task. */
#define OV_SELF_02125688
#define OV015A_V_WIFIPLAYB_HEAPALLOC_2
#define OV015A_V_WIFIPLAYB_SPRITEGETCELLBASE_2
#define OV015A_V_WIFIPLAYB_TASKCREATE_3
#include "psz_ov015_a.h"

void WifiPlayA_SpinnerCreate(unsigned int mode) {
    if (!g_WifiPlayA_SpinnerState) {
        g_WifiPlayA_SpinnerState = WifiPlayB_HeapAlloc(12, 4);
        g_WifiPlayA_SpinnerState->mode = (signed char)mode;
        g_WifiPlayA_SpinnerState->sprite = WifiPlayB_SpriteGetCellBase(0, g_WifiPlayA_SpinnerCellIds[mode][0]);
        *g_WifiPlayA_SpinnerState->sprite = (*g_WifiPlayA_SpinnerState->sprite & 0xfe00ff00) | 0x00e50026;
        (OV_PTR(unsigned short *, g_WifiPlayA_SpinnerState->sprite))[2] = ((OV_PTR(unsigned short *, g_WifiPlayA_SpinnerState->sprite))[2] & ~0x0c00) | 0x800;
        g_WifiPlayA_SpinnerState->task = WifiPlayB_TaskCreate(0, WifiPlayA_SpinnerTick, 0, 120);
    }
}
