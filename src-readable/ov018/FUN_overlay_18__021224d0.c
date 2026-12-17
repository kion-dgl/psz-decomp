// FUN_overlay_18__021224d0 - readable. matched: src/ov018/FUN_overlay_18__021224d0.c
/* Allocate and construct the 2D backdrop preview manager singleton when absent. */
#define OV_SELF_021224D0
#include "psz_ov018.h"

void WirelessMenu_BackdropCreate(void)
{
    if (!g_WirelessMenu_BackdropSlot[0]) {
        void *backdrop = psz_new(28);
        if (backdrop)
            backdrop = WirelessMenu_BackdropCtor(backdrop);
        g_WirelessMenu_BackdropSlot[0] = backdrop;
    }
}
