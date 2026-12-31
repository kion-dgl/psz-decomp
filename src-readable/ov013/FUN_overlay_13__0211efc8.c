// FUN_overlay_13__0211efc8 - readable. matched: src/ov013/FUN_overlay_13__0211efc8.c
/* Store the currently highlighted room index in the overlay state. */
#define OV_SELF_0211efc8
#include "psz_ov013.h"

void MpLobby_SetSelectedRoom(int selected_room)
{
    g_MpLobby_State.core.selected_room = selected_room;
}
