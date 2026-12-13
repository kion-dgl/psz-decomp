// FUN_overlay_13__0211e990 - readable. matched: src/ov013/FUN_overlay_13__0211e990.c
/* Construct the lobby mode selection menu and spawn the local player preview in slot 0. */
#define OV_SELF_0211e990
#include "psz_ov013.h"

MpModeSelectMenu *MpModeSelectMenu_Ctor(MpModeSelectMenu *menu, int initial_mode)
{
    unsigned int player_record[25];
    void *hud_sys;

    ShopRangeCursor_Ctor(menu, 2, 1);
    menu->vtable = g_MpLobby_ModeSelectVtable;
    PartyMgr_ResetGlobal();
    if (initial_mode > 0 && initial_mode < 2) {
        menu->item_count = 2;
        menu->selected = initial_mode;
    }
    if (G8SaveMgr_HasLoadedProfile(EquipBag_GetInstance())) {
        PSZ_Str16_Init(player_record);
        PSZ_Str16_Init(player_record + 4);
        if (SaveSlot_CopySummaryRecord(EquipBag_GetInstance(), player_record)) {
            hud_sys = HudSys_GetGlobalState();
            if (hud_sys)
                LobbyPreview_SpawnMember(hud_sys, 0, player_record, WifiRoster_GetStatusBlockPtr());
        }
    }
    if (!SubHudMgr_Exists())
        SubHudMgr_Create();
    SubHudMgr_GetOrCreate()->layout_id = 16;
    return menu;
}
