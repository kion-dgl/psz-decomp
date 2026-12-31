// FUN_overlay_14__02121070 - readable. matched: src/ov014/FUN_overlay_14__02121070.c
/* Construct the 5-option main mode select panel and switch sub-HUD mode to 8. */
#define OV_SELF_02121070
#include "psz_ov014.h"

void *MainMenu_ModeSelectCtor(MainMenuModeSelect *panel, int option_unused)
{
    ShopRangeCursor_Ctor(panel, 5, 1);
    panel->vtable = OV_U32(g_MainMenu_ModeSelectVtable);
    SubHudMgr_GetOrCreate()->hud_mode = 8;
    return panel;
}
