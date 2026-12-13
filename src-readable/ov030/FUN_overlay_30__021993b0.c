// FUN_overlay_30__021993b0 - readable. matched: src/ov030/FUN_overlay_30__021993b0.c
/* Handle Eulad damage event: queue flinch state when hitstun flag is valid. */
#define OV_SELF_021993B0
#include "psz_ov030.h"

void EnemyShrine_EuladAiOnDamage(EnemyShrineSimpleAi *ai, unsigned int hit_info, unsigned int dmg_kind, unsigned int flinch_id)
{
    if (flinch_id != ENEMY_SHRINE_HANDLE_NONE_U)
        StageStateMachine_QueueNext(ai, ai->flinch_state);
}
