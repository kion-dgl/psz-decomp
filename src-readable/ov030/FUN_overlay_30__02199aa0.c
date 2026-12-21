// FUN_overlay_30__02199aa0 - readable. matched: src/ov030/FUN_overlay_30__02199aa0.c
/* Handle Phobos death event: queue death state and lock further AI state changes. */
#define OV_SELF_02199AA0
#include "psz_ov030.h"

void EnemyShrine_PhobosAiOnDeath(EnemyShrinePhobosAi *ai)
{
    StageStateMachine_QueueNext(ai, ai->death_state);
    ai->state_flags |= 1u;
}
