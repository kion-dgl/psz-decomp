// FUN_overlay_18__02122d00 - readable. matched: src/ov018/FUN_overlay_18__02122d00.c
/* Allocate and construct the 3D character preview stage singleton when absent. */
#define OV_SELF_02122D00
#include "psz_ov018.h"

void WirelessMenu_StageCreate(void)
{
    if (!g_WirelessMenu_StageSlot[0]) {
        void *stage = psz_new(56);
        if (stage)
            stage = WirelessMenu_StageCtor(stage);
        g_WirelessMenu_StageSlot[0] = stage;
    }
}
