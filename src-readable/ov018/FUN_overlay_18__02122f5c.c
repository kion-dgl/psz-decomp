// FUN_overlay_18__02122f5c - readable. matched: src/ov018/FUN_overlay_18__02122f5c.c
/* Configure main BG0/BG3 registers and load the normal or alternate 3D stage BG3 backdrop. */
#define OV_SELF_02122F5C
#include "psz_ov018.h"

void WirelessMenu_StageLoadBg3(unsigned char *stage, int alternate)
{
    void *bg_asset;
    OV018_REG_BG0CNT_MAIN = OV018_REG_BG0CNT_MAIN & ~3;
    G2_SetVisiblePlaneMask(1);
    G2_SetVisiblePlaneMask(8);
    OV018_REG_BG3CNT_MAIN = (OV018_REG_BG3CNT_MAIN & 0x43) | 0x84;
    if (!alternate) {
        bg_asset = g_WirelessMenu_StageBg3Paths[1];
        if (g_WirelessMenu_OptionsFlags.flags[1] == 1)
            bg_asset = g_WirelessMenu_StageBg3Paths[3];
        G2dBgLayer_LoadSync(stage + 4, bg_asset, 3, 0, 1);
    } else {
        bg_asset = g_WirelessMenu_StageBg3Paths[2];
        if (g_WirelessMenu_OptionsFlags.flags[1] == 1)
            bg_asset = g_WirelessMenu_StageBg3Paths[0];
        G2dBgLayer_LoadSync(stage + 4, bg_asset, 3, 0, 1);
    }
}
