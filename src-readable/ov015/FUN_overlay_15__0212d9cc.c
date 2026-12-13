// FUN_overlay_15__0212d9cc - readable. matched: src/ov015/FUN_overlay_15__0212d9cc.c
/* Configure OAM coordinates and tile index for a toggle icon sprite. */
#define OV_SELF_0212D9CC
#include "psz_ov015_a.h"

void WifiPlayA_ManualSettingsSetToggleOam(int kind, int mode, int index)
{
    unsigned short x[5];
    WifiPlayA_Oam_0212D9CC **slot;
    unsigned int graphic;

    x[0] = 204;
    x[1] = 192;
    x[2] = 192;
    x[3] = 143;
    x[4] = 143;
    slot = (WifiPlayA_Oam_0212D9CC **)(OV015A_U8P_AT(g_WifiPlayA_ManualSettingsState, 8) + 24 + index * 4);
    if ((unsigned int)(kind - 1) <= 1) {
        if (WifiPlayA_ManualSettingsRowToItem(index) == 2)
            slot = (WifiPlayA_Oam_0212D9CC **)(OV015A_U8P_AT(g_WifiPlayA_ManualSettingsState, 8) + 44); else
                slot = (WifiPlayA_Oam_0212D9CC **)(OV015A_U8P_AT(g_WifiPlayA_ManualSettingsState, 8) + 48);
    }
    graphic = g_WifiPlayA_ManualActionRects[kind][mode];
    if (graphic) {
        unsigned int v;
        unsigned int *dst;
        WifiPlayB_SpriteApplyCell(0, graphic, *slot);
        v = ((unsigned int)x[kind] << 23) >> 7;
        dst = OV_PTR(unsigned int *, *slot);
        *dst = v | (*dst & 0xfe00ff00u);
        (*slot)->prio = 3;
    } else {
        *OV_PTR(unsigned int *, (*slot)) = (*OV_PTR(unsigned int *, (*slot)) & 0xfe00ff00u) | 0x01000000;
    }
}
