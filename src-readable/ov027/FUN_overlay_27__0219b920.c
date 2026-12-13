// FUN_overlay_27__0219b920 - readable. matched: src/ov027/FUN_overlay_27__0219b920.c
/* Handle Tiger death callback: queue death state and set lock bit. */
#define OV_SELF_0219B920
#include "psz_ov027.h"

void EnemyMakara_TigerAiOnDeath(EnemyMakaraTigerAi *ai)
{
    StageStateMachine_QueueNext(ai, ai->state_death);
    ai->lock_flags |= 1;
}
