// FUN_overlay_13__0211e750 - readable. matched: src/ov013/FUN_overlay_13__0211e750.c
/* Destroy the room browser menu's row and status text canvases without freeing the menu object. */
#define OV_SELF_0211e750
#include "psz_ov013.h"

MpRoomListMenu *MpRoomListMenu_Dtor(MpRoomListMenu *menu)
{
    int slot_index;

    menu->vtable = g_MpLobby_RoomListVtable;
    for (slot_index = 0; slot_index < 4; slot_index++) {
        TextBoxCanvas_ClearSurface(&menu->room_slots[slot_index], 0);
        PaletteFade_Reset(&menu->room_slots[slot_index]);
    }
    TextBoxCanvas_ClearSurface(&menu->status_box, 0);
    PaletteFade_Reset(&menu->status_box);
    PaletteFade_NullCallback(&menu->status_box);
    crt_destroy_array(menu->room_slots, 4, sizeof(MpTextCanvas), PaletteFade_NullCallback);
    return menu;
}
