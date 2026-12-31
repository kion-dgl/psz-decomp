// FUN_overlay_14__0211fe40 - readable. matched: src/ov014/FUN_overlay_14__0211fe40.c
/* Construct the keyboard menu panel, hide sub-HUD, create keyboard, and preload active name. */
#define OV_SELF_0211FE40
#include "psz_ov014.h"

void *MainMenu_KbPanelCtor(MainMenuKbPanel *panel)
{
    int kb_desc[2];
    void *active_record;

    panel->vtable = OV_U32(g_MainMenu_KbPanelVtable);
    panel->closed = 0;
    SubHudMgr_Destroy();
    kb_desc[0] = 0;
    kb_desc[1] = -1;
    kb_desc[0] = 0;
    MainMenu_KbCreate(kb_desc);
    if (G8SaveMgr_HasLoadedProfile(EquipBag_GetInstance())) {
        active_record = SaveMgr_GetActiveRecord(EquipBag_GetInstance());
        MainMenu_KbSetTaggedName(MainMenu_KbGetInstance(), active_record);
    }
    return panel;
}
