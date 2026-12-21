// FUN_overlay_13__0211e640 - readable. matched: src/ov013/FUN_overlay_13__0211e640.c
/* Construct the multiplayer room browser menu and initialize its room row and status text canvases. */
#define OV_SELF_0211e640
#define OV013_ARM_INTERWORK_DECLS
#include "psz_ov013.h"

MpRoomListMenu *MpRoomListMenu_Ctor(MpRoomListMenu *menu)
{
    MpTextCanvasDesc row_desc, status_desc, row_template;
    int tile_total, slot_index, pos_y, span_width;

    ShopRangeCursor_Ctor(menu, 0, 1);
    menu->vtable = g_MpLobby_RoomListVtable;
    menu->room_count = 0;
    crt_construct_array(menu->room_slots, 4, sizeof(MpTextCanvas), PaletteFade_Ctor, PaletteFade_NullCallback);
    PaletteFade_Ctor(&menu->status_box);
    if (!SubHudMgr_Exists())
        SubHudMgr_Create();
    AT1_MI_CpuFillFast(0, G10_GxSubBg1ScrPtr(), 2048);

    tile_total = 0;
    slot_index = 0;
    row_template = g_MpLobby_RoomRowCanvasDesc;
    do {
        row_desc = row_template;
        row_desc.tile_base = tile_total + 1;
        pos_y = slot_index * 22 + 61;
        row_desc.pos_y = pos_y;
        TextCanvas_InitFromDesc(&menu->room_slots[slot_index], &row_desc);
        span_width = TextBox_CalcTileSpan(&menu->room_slots[slot_index], 90, 24);
        tile_total += span_width * TextBox_CalcTileSpan(&menu->room_slots[slot_index], 10, pos_y);
        slot_index++;
    } while (slot_index < 4);

    status_desc = g_MpLobby_StatusCanvasDesc;
    status_desc.tile_base = tile_total + 1;
    TextCanvas_InitFromDesc(&menu->status_box, &status_desc);
    TextBoxCanvas_ClearSurface(&menu->status_box, 0);
    SubHudMgr_GetOrCreate()->layout_id = 146;
    MpRoomListMenu_SetStatusText(menu, 3, 0);
    return menu;
}
