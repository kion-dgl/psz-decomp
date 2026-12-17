// FUN_overlay_13__0211ed38 - readable. matched: src/ov013/FUN_overlay_13__0211ed38.c
/* Advance party wait room state, synchronize 3D member previews from zone cards, and cycle status banners. */
#define OV_SELF_0211ed38
#include "psz_ov013.h"

int MpWaitRoomMenu_Update(MpWaitRoomMenu *menu)
{
    MpLobbyPreviewRecord preview_rec;
    MpZoneCardSlot *zone_slots;
    void *hud_sys;

    if (ScreenFade_IsAnyActive())
        return 1;

    if (menu->wait_state != 2 && menu->role_mode == 1 && NetSession_GetActivePeerCount() == 0) {
        menu->wait_state = 2;
        MpWaitRoomMenu_SetBanner(menu, 0);
    }

    switch (menu->wait_state) {
    case 1:
        if (NetSession_GetSubMode() == 2)
            menu->wait_state = 3;
        break;
    case 0:
        if (NetSession_GetSubMode() == 1) {
            menu->wait_state = 1;
            MpWaitRoomMenu_SetBanner(menu, 0);
        }
        break;
    }

    if (menu->prompt_sprite)
        UiV6_PromptSpriteSetVisible(menu->prompt_sprite, 1);

    zone_slots = ZoneCard_GetGlobalTable();
    hud_sys = HudSys_GetGlobalState();

    if (zone_slots) {
        int slot_index;
        if (menu->need_clear_slot0) {
            for (slot_index = 0; slot_index < 4; slot_index++) {
                if (ZoneCard_IsEmpty(&zone_slots[slot_index]) == 0) {
                    HudSlotGroup_ClearSlot(hud_sys, 0);
                    menu->need_clear_slot0 = 0;
                    break;
                }
            }
        }
        if (menu->need_clear_slot0 == 0) {
            for (slot_index = 0; slot_index < 4; slot_index++, zone_slots++) {
                if (ZoneCard_IsEmpty(zone_slots) == 0) {
                    if (PartyHud_IsSlotOccupied(hud_sys, slot_index) == 0) {
                        PSZ_Str16_Init(&preview_rec.player_name);
                        PSZ_Str16_Init(&preview_rec.greeting_name);
                        preview_rec.player_name = zone_slots->player_name;
                        preview_rec.greeting_name = zone_slots->greeting_name;
                        preview_rec.appearance[0] = OV_U8(zone_slots->class_info[0]);
                        preview_rec.appearance[1] = OV_U8(zone_slots->class_info[1]);
                        preview_rec.appearance[2] = OV_U8(zone_slots->class_info[2]);
                        preview_rec.appearance[3] = OV_U8(zone_slots->class_info[3]);
                        preview_rec.appearance[4] = zone_slots->visual_params[0];
                        preview_rec.appearance[5] = zone_slots->visual_params[1];
                        preview_rec.appearance[6] = zone_slots->visual_params[2];
                        preview_rec.appearance[7] = zone_slots->visual_params[3];
                        preview_rec.appearance[8] = zone_slots->visual_params[4];
                        preview_rec.appearance[9] = zone_slots->visual_params[5];
                        preview_rec.appearance[10] = zone_slots->visual_params[6];
                        preview_rec.appearance[11] = zone_slots->visual_params[7];
                        preview_rec.appearance[0x36] = zone_slots->race_flags;
                        LobbyPreview_SpawnMember(hud_sys, slot_index, &preview_rec, ZoneCard_ResolveOrDefault(zone_slots, 0));
                    }
                } else if (PartyHud_IsSlotOccupied(hud_sys, slot_index))
                    HudSlotGroup_ClearSlot(hud_sys, slot_index);
            }
        }
    }

    if (menu->wait_state >= 0 && menu->wait_state < 4) {
        menu->banner_timer--;
        if (menu->banner_timer <= 0)
            MpWaitRoomMenu_SetBanner(menu, !menu->banner_page);
    }

    return 1;
}
