// FUN_overlay_13__0211f904 - readable. matched: src/ov013/FUN_overlay_13__0211f904.c
/* Construct the lobby scene core's embedded menu holder with default event state. */
#define OV_SELF_0211f904
#include "psz_ov013.h"

MpLobbySceneCore *MpLobby_CtorSceneCore(MpLobbySceneCore *core)
{
    core->holder.menu_index = 0;
    core->holder.active_menu = 0;
    core->holder.pending_event = g_MpLobby_DefaultEventTable[1];
    core->holder.fade_mode = 0;
    MpLobby_CleanupMenuHolder(&core->holder);
    return core;
}
