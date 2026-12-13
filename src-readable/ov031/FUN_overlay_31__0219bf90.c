// FUN_overlay_31__0219bf90 - readable. matched: src/ov031/FUN_overlay_31__0219bf90.c
/* Force the Mother Core AI into its death state and set the terminal control flag. */
#define OV_SELF_0219BF90
#include "psz_ov031.h"

void BossMother_CoreAiForceDeath(BossMotherCoreAi *ai)
{
    StageStateMachine_QueueNext(ai, ai->st_death);
    ai->ctrl_flags |= 1;
}
