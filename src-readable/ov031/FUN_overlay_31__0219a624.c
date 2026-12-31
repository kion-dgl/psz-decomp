// FUN_overlay_31__0219a624 - readable. matched: src/ov031/FUN_overlay_31__0219a624.c
/* Force the Blade AI into its death state and set the terminal control flag. */
#define OV_SELF_0219A624
#include "psz_ov031.h"

void BossMother_BladeAiForceDeath(BossMotherBladeAi *ai)
{
    StageStateMachine_QueueNext(ai, ai->st_death);
    ai->ctrl_flags |= 1;
}
