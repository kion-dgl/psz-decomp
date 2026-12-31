// FUN_overlay_18__02122954 - readable. matched: src/ov018/FUN_overlay_18__02122954.c
/* Destroy the race/class selection panel, releasing all 4 sprite banks and clearing BG0 VRAM. */
#define OV_SELF_02122954
#include "psz_ov018.h"

void *WirelessMenu_ClassPanelDtor(int *panel)
{
    int slot_idx;
    unsigned int byte_len;
    panel[0] = OV_U32(g_WirelessMenu_ClassPanelVtable);
    for (slot_idx = 0; slot_idx < 4; slot_idx++) {
        if (panel[5 + slot_idx] != -1)
            G2dResMgr_ReleaseHandle(G2dResMgr_GetInstance(), panel + 5 + slot_idx);
    }
    SpriteBank_PurgeKey(G2dResMgr_GetInstance(), 2);
    byte_len = OV018_BG_CHAR_SIZE_U(panel[4]);
    AT1_MI_CpuFillFast(0, G2_GetBG0CharPtr(), byte_len);
    byte_len = OV018_BG_SCR_SIZE_U(panel[4]);
    AT1_MI_CpuFillFast(0, G2_GetBG0ScrPtr(), byte_len);
    UiV6_TouchMenuBaseDtor(panel + 4);
    return panel;
}
