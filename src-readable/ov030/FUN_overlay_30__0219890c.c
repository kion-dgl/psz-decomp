// FUN_overlay_30__0219890c - readable. matched: src/ov030/FUN_overlay_30__0219890c.c
/* Handle Eulid damage event: queue flinch state when hitstun flag is valid. */
#define OV_SELF_0219890C
#include "psz_ov030.h"

void EnemyShrine_EulidAiOnDamage(EnemyShrineSimpleAi *ai, unsigned int hit_info, unsigned int dmg_kind, unsigned int flinch_id)
{
    if (flinch_id != ENEMY_SHRINE_HANDLE_NONE_U)
        StageStateMachine_QueueNext(ai, ai->flinch_state);
}
