// FUN_overlay_19__0219b268 - readable. matched: src/ov019/FUN_overlay_19__0219b268.c
/* Tick Dark Falz's AI controller: when idle, select a new action on the host and dispatch pending commands. */
#define OV_SELF_0219B268
#include "psz_ov019.h"

void BossDarkFalz_AiTick(void *ai_ctrl)
{
    if (BossDarkFalz_AiIsBusy(ai_ctrl) != 1) {
        if (GameConfig_IsLocalPlayerContext(g_BossDarkFalz_GameConfig) == 1)
            BossDarkFalz_AiSelectNextAction(ai_ctrl);
        BossDarkFalz_AiDispatchCmd(ai_ctrl);
    }
}
