// FUN_overlay_9__0211f830 - readable. matched: src/ov009/FUN_overlay_9__0211f830.c
/* Construct the 3-item wireless mode-select cursor menu and ensure the sub-HUD manager exists. */
#define OV_SELF_0211F830
#include "psz_ov009.h"

void *OptionMenu_ModeSelectCtor(int *menu, int initial_idx)
{
    ShopRangeCursor_Ctor(menu, 3, 1);
    menu[0] = OV_U32(g_OptionMenu_ModeSelectVtable);
    menu[4] = 1;
    if (initial_idx >= 0 && initial_idx < 3) {
        menu[2] = 3;
        menu[1] = initial_idx;
    }
    if (!SubHudMgr_Exists())
        SubHudMgr_Create();
    OV_S32_AT(SubHudMgr_GetOrCreate(), 20) = 96;
    return menu;
}
