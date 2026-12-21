// FUN_overlay_27__0219ad24 - readable. matched: src/ov027/FUN_overlay_27__0219ad24.c
/* Handle Bat death callback: record killer handle, queue death state, and lock AI. */
#define OV_SELF_0219AD24
#include "psz_ov027.h"

void EnemyMakara_BatAiOnDeath(EnemyMakaraBatAi *ai, const int *killer_record)
{
    ai->target_handle = *killer_record;
    StageStateMachine_QueueNext(ai, ai->state_death);
    ai->lock_flags |= 1;
}
