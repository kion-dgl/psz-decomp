// FUN_overlay_13__0211effc - readable. matched: src/ov013/FUN_overlay_13__0211effc.c
/* Reset all lobby scene core fields and release any active submenu holder. */
#define OV_SELF_0211effc
#include "psz_ov013.h"

void MpLobby_ResetSceneCore(MpLobbySceneCore *core)
{
    core->net_phase = 0;
    core->selected_mode = 0;
    core->selected_room = 0;
    core->reserved_a = 0;
    core->reserved_b = 0;
    core->active_slot = -1;
    core->reserved_c = 0;
    core->reserved_d = 0;
    MpLobby_CleanupMenuHolder(&core->holder);
}
