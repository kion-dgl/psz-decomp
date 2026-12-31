// FUN_overlay_15__02134478 - readable. matched: src/ov015/FUN_overlay_15__02134478.c
/* Invoke WM_SetLifeTime/measure-channel helper with fixed scan timing. */
#define OV_SELF_02134478
#include "psz_ov015_b.h"

int WifiPlayB_WmStartMeasureChannel(unsigned a, unsigned short b) {
    return WM_SetLifeTime(a, 3, 17, b, 30);
}
