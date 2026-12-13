// FUN_overlay_14__0211fea4 - readable. matched: src/ov014/FUN_overlay_14__0211fea4.c
/* Deleting destructor for the keyboard menu panel. */
#define OV_SELF_0211FEA4
#include "psz_ov014.h"

void *MainMenu_KbPanelDeletingDtor(MainMenuKbPanel *panel)
{
    panel->vtable = OV_U32(g_MainMenu_KbPanelVtable);
    MainMenu_KbDestroy();
    SubHudMgr_Create();
    psz_delete(panel);
    return panel;
}
