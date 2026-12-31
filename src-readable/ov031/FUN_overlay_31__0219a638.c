// FUN_overlay_31__0219a638 - readable. matched: src/ov031/FUN_overlay_31__0219a638.c
/* Queue a pending Blade AI command, overriding to flinch (5) if the orb is ready. */
#define OV_SELF_0219A638
#include "psz_ov031.h"

int BossMother_BladeAiQueueCmd(BossMotherBladeAi *ai, int cmd)
{
    if (cmd != 6 && BossMother_OrbPartIsReady(&OV_PTR(BossMotherBladeActor *, ai->actor)->orb) == 1)
        cmd = 5;
    ai->pending_cmd = cmd;
    return 0;
}
