// FUN_overlay_15__021342c0 - readable. matched: src/ov015/FUN_overlay_15__021342c0.c
/* Store the WM work buffer pointer at context word 2. */
#define OV_SELF_021342C0
#include "psz_ov015_b.h"

unsigned int WifiPlayB_WmSetWorkPtr(unsigned int value) {
    unsigned int *context=g_WifiPlayB_WmMgrCtx[1];
    context[2]=value;
    return value;
}
