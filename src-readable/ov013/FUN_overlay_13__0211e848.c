// FUN_overlay_13__0211e848 - readable. matched: src/ov013/FUN_overlay_13__0211e848.c
/* Refresh discovered wireless rooms, draw the four room row banners and host names, and record selection. */
#define OV_SELF_0211e848
#include "psz_ov013.h"

static __inline void MpRoomListMenu_SetRange(MpRoomListMenu *menu, int count, int selected)
{
    menu->item_count = count;
    menu->selected = selected;
}

int MpRoomListMenu_Update(MpRoomListMenu *menu)
{
    int parent_count = Wireless_GetParentCount();
    int selected;
    MpSubHudMgr *renderer;
    MpSpriteItem banner;

    if (parent_count != menu->room_count && parent_count <= 4) {
        int slot_index;
        for (slot_index = 0; slot_index < menu->room_count; slot_index++)
            TextBoxCanvas_ClearSurface(&menu->room_slots[OV_U32(slot_index)], 0);
        menu->room_count = parent_count;
        MpRoomListMenu_SetRange(menu, parent_count, menu->selected);
    }

    selected = menu->selected;
    renderer = SubHudMgr_GetOrCreate();
    NNS_G2dPushMtx();
    {
        int row_index;
        for (row_index = 0; row_index < 4; row_index++) {
            banner.glyph = 0;
            banner.palette = 0;
            banner.priority = 0;
            banner.glyph = 0;
            banner.palette = 0;
            banner.priority = 0;
            banner.y = 0;
            banner.x = 0;
            if (selected >= 0 && selected < menu->room_count && selected == row_index)
                banner.glyph = 14;
            else
                banner.glyph = 13;
            banner.x = 0x80000;
            banner.y = (OV_U32(row_index) * 22 + 246) << 12;
            SubHudSlot_SubmitSprite(renderer, &banner, 3);
        }
    }
    NNS_G2dPopMtx();
    {
        int room_index;
        for (room_index = 0; room_index < menu->room_count; room_index++) {
            MpWirelessParentInfo *parent_info = Wireless_GetParentInfo(room_index);
            void *zone_card = 0;
            if (parent_info)
                zone_card = parent_info->zone_card;
            TextBoxCanvas_ClearSurface(&menu->room_slots[OV_U32(room_index)], 0);
            if (zone_card && !ZoneCard_IsEmpty(zone_card))
                TextLayer_DrawWideStr(&menu->room_slots[OV_U32(room_index)], ZoneCard_ResolveOrDefault(zone_card, 0), 0, 0, 2);
        }
    }
    FieldHudPrompt_RenderOverlays(renderer);
    MpLobby_SetSelectedRoom(selected);
    return 0;
}
