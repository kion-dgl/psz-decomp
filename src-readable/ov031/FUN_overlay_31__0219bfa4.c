// FUN_overlay_31__0219bfa4 - readable. matched: src/ov031/FUN_overlay_31__0219bfa4.c
/* Queue a pending Mother Core AI command and return 0. */
#define OV_SELF_0219BFA4
#include "psz_ov031.h"

int BossMother_CoreAiQueueCmd(BossMotherCoreAi *ai, int cmd)
{
    ai->pending_cmd = cmd;
    return 0;
}
