// FUN_overlay_14__0211fe8c - readable. matched: src/ov014/FUN_overlay_14__0211fe8c.c
/* Destruct the keyboard menu panel, destroy the soft keyboard, and restore the sub-HUD. */
#define OV_SELF_0211FE8C
#include "psz_ov014.h"

void *MainMenu_KbPanelDtor(MainMenuKbPanel *panel)
{
    panel->vtable = OV_U32(g_MainMenu_KbPanelVtable);
    MainMenu_KbDestroy();
    SubHudMgr_Create();
    return panel;
}
