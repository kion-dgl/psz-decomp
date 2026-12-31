// FUN_overlay_18__021224f4 - readable. matched: src/ov018/FUN_overlay_18__021224f4.c
/* Destroy the 2D backdrop preview manager singleton via its deleting destructor. */
#define OV_SELF_021224F4
#include "psz_ov018.h"

void WirelessMenu_BackdropDestroy(void)
{
    void *backdrop = g_WirelessMenu_BackdropSlot[0];
    if (backdrop) {
        if (backdrop) {
            if (backdrop)
                OV018_VCALL_SLOT(backdrop, 2);
            g_WirelessMenu_BackdropSlot[0] = 0;
        }
    }
}
