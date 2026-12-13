// FUN_overlay_9__0211ff34 - readable. matched: src/ov009/FUN_overlay_9__0211ff34.c
/* Poll lobby state transitions, sync all 4 party preview slots from zone cards, and tick the message banner. */
#include "psz_ov009.h"

int OptionMenu_LobbyWaitUpdate(int *menu, short *out_event)
{
    int transitioned = 0;
    int action_key;
    int slot_idx;
    const void *zone_table;
    void *hud_state = 0;

    if (OV_U32(menu[2]) <= 2) {
        action_key = OptionMenu_GetActionCode(OptionMenu_GetState());
        if (action_key != OptionMenu_LobbyWaitGetExpectedKey(menu)) {
            if (action_key == 7) {
                transitioned = 1;
                menu[2] = 1;
                OptionMenu_LobbyWaitSelectMessage(menu, 0);
            } else if (OptionMenu_IsStateReady()) {
                out_event[0] = 10;
                transitioned = 1;
                out_event[1] = action_key;
                menu[2] = 3;
            }
        }
    }
    UiV6_PromptSpriteSetVisible(OV_OFF_PTR(menu, 84), 0);
    if (menu[2] == 0 && menu[1] == 1)
        UiV6_PromptSpriteSetVisible(OV_OFF_PTR(menu, 84), 2);
    zone_table = ZoneCard_GetGlobalTable();
    hud_state = HudSys_GetGlobalState();
    if (zone_table && hud_state) {
        if (menu[3]) {
            for (slot_idx = 0; slot_idx < 4; slot_idx++) {
                if (!ZoneCard_IsEmpty(OV_OFF_PTR(zone_table, slot_idx * 80))) {
                    HudSlotGroup_ClearSlot(hud_state, 0);
                    menu[3] = 0;
                    break;
                }
            }
        }
        if (!menu[3]) {
            for (slot_idx = 0; slot_idx < 4; slot_idx++) {
                if (!ZoneCard_IsEmpty(OV_OFF_PTR(zone_table, slot_idx * 80))) {
                    if (!PartyHud_IsSlotOccupied(hud_state, slot_idx)) {
                        OptionMenuAppearance appearance;
                        const OptionMenuZoneRecord *card;

                        PSZ_Str16_Init(&appearance.char_name);
                        PSZ_Str16_Init(&appearance.nick_name);
                        card = OV_PTR(const OptionMenuZoneRecord *, OV_U32(zone_table) + slot_idx * 80);
                        appearance.char_name = card->char_name;
                        appearance.nick_name = card->nick_name;
                        appearance.tags[0] = card->tags[0];
                        appearance.tags[1] = card->tags[1];
                        appearance.tags[2] = card->tags[2];
                        appearance.tags[3] = card->tags[3];
                        appearance.attrs[0] = card->attrs[0];
                        appearance.attrs[1] = card->attrs[1];
                        appearance.attrs[2] = card->attrs[2];
                        appearance.attrs[3] = card->attrs[3];
                        appearance.attrs[4] = card->attrs[4];
                        appearance.attrs[5] = card->attrs[5];
                        appearance.attrs[6] = card->attrs[6];
                        appearance.attrs[7] = card->attrs[7];
                        appearance.tail_flag = card->tail_flag;
                        LobbyPreview_SpawnMember(hud_state, slot_idx, &appearance,
                                                 ZoneCard_ResolveOrDefault(OV_OFF_PTR(zone_table, slot_idx * 80),
                                                                           slot_idx != G8Lobby_GetCurrentSlot()));
                    }
                } else if (PartyHud_IsSlotOccupied(hud_state, slot_idx))
                    HudSlotGroup_ClearSlot(hud_state, slot_idx);
            }
        }
    }
    if (menu[2] >= 0 && menu[2] < 4) {
        menu[19] = OV_U32(menu[19]) - 1;
        if (menu[19] <= 0)
            OptionMenu_LobbyWaitSelectMessage(menu, menu[20] == 0);
    }
    return transitioned;
}
