// FUN_overlay_18__02122d24 - readable. matched: src/ov018/FUN_overlay_18__02122d24.c
/* Destroy the 3D character preview stage singleton via its deleting destructor. */
#define OV_SELF_02122D24
#include "psz_ov018.h"

void WirelessMenu_StageDestroy(void)
{
    void *stage = g_WirelessMenu_StageSlot[0];
    if (stage) {
        if (stage) {
            if (stage)
                OV018_VCALL_SLOT(stage, 2);
            g_WirelessMenu_StageSlot[0] = 0;
        }
    }
}
