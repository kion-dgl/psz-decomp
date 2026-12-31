// FUN_overlay_29__02199094 - readable. matched: src/ov029/FUN_overlay_29__02199094.c
/* Transition Finjer AI to flinch state on a valid hit reaction. */
#define OV_SELF_02199094
#include "psz_ov029.h"

void EnemyArca_FinjerAiOnHit(EnemyArcaFinjerAi *ai, unsigned int hit_kind, unsigned int hit_power, unsigned int hit_reaction)
{
    if (hit_reaction != ENEMY_ARCA_HANDLE_NONE_U)
        StageStateMachine_QueueNext(ai, ai->state_flinch);
}
