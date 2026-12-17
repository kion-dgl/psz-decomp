// FUN_overlay_31__0219b0a0 - readable. matched: src/ov031/FUN_overlay_31__0219b0a0.c
/* Initialize Mother Core spawn position and clear actor state flag bit 3. */
#define OV_SELF_0219B0A0
#include "psz_ov031.h"

void BossMother_CoreInitPosition(BossMotherCoreActor *core)
{
    core->pos = g_BossMother_CoreStartPos;
    StageActor_ClearStateFlagBit3(core);
}
