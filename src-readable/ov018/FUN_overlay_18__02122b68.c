// FUN_overlay_18__02122b68 - readable. matched: src/ov018/FUN_overlay_18__02122b68.c
/* Configure sub BG3 registers and load the race/class panel background and 4 sprite banks. */
#define OV_SELF_02122B68
#include "psz_ov018.h"

void WirelessMenu_ClassPanelLoadRes(int *panel)
{
    int slot_idx;
    unsigned int plane_bits = (OV018_REG_DISPCNT_SUB & 0x1f00) >> 8;
    OV018_REG_DISPCNT_SUB = (OV018_REG_DISPCNT_SUB & 0xffffe0ff) | ((plane_bits | 8) << 8);
    OV018_REG_BG3CNT_SUB = (OV018_REG_BG3CNT_SUB & 0x43) | 0x490;
    G2dBgLayer_LoadSync(panel + 4, g_WirelessMenu_ClassBgPath[0], 7, 4, 4);
    for (slot_idx = 0; slot_idx < 4; slot_idx++) {
        if (panel[5 + slot_idx] == -1)
            panel[5 + slot_idx] = G10_GfxLoadSubAsset(G2dResMgr_GetInstance(),
                                                      g_WirelessMenu_ClassSpritePaths[slot_idx],
                                                      g_WirelessMenu_ClassResTable.shared_asset, 2);
    }
}
