// FUN_overlay_9__0211fc58 - readable. matched: src/ov009/FUN_overlay_9__0211fc58.c
/* Construct the 2-item join-mode selector menu and spawn the local character preview if a save is loaded. */
#define OV_SELF_0211FC58
#include "psz_ov009.h"

void *OptionMenu_JoinModeCtor(int *menu, int initial_idx)
{
    unsigned short summary_buf[50];
    void *hud_state;

    ShopRangeCursor_Ctor(menu, 2, 1);
    menu[0] = OV_U32(g_OptionMenu_JoinModeVtable);
    menu[4] = 1;
    if (initial_idx > 0 && initial_idx < 2) {
        menu[2] = 2;
        menu[1] = initial_idx;
    }
    if (!SubHudMgr_Exists())
        SubHudMgr_Create();
    hud_state = HudSys_GetGlobalState();
    if (hud_state && !PartyHud_IsSlotOccupied(hud_state, 0) && G8SaveMgr_HasLoadedProfile(EquipBag_GetInstance())) {
        PSZ_Str16_Init(summary_buf);
        PSZ_Str16_Init(summary_buf + 8);
        if (SaveSlot_CopySummaryRecord(EquipBag_GetInstance(), summary_buf))
            LobbyPreview_SpawnMember(hud_state, 0, summary_buf, WifiRoster_GetStatusBlockPtr());
    }
    OV_S32_AT(SubHudMgr_GetOrCreate(), 20) = 96;
    return menu;
}
