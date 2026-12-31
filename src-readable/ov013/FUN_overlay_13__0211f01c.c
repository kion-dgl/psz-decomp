// FUN_overlay_13__0211f01c - readable. matched: src/ov013/FUN_overlay_13__0211f01c.c
/* Destroy the HUD singleton, delete any active lobby submenu, and reset the pending event pair. */
#define OV_SELF_0211f01c
#include "psz_ov013.h"

void MpLobby_CleanupMenuHolder(MpLobbyMenuHolder *holder)
{
    HudMgr_DestroySingleton(holder);
    MP_SAFE_VDELETE(holder->active_menu, 5);
    G8PairSlot_Copy8(&holder->pending_event, g_MpLobby_ResetEventPair);
    holder->fade_mode = 0;
}
