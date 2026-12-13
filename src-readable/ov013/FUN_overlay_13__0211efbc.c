// FUN_overlay_13__0211efbc - readable. matched: src/ov013/FUN_overlay_13__0211efbc.c
/* Store the currently highlighted lobby mode index in the overlay state. */
#define OV_SELF_0211efbc
#include "psz_ov013.h"

void MpLobby_SetSelectedMode(int selected_mode)
{
    g_MpLobby_State.core.selected_mode = selected_mode;
}
