// FUN_overlay_24__021982fc - readable. matched: src/ov024/FUN_overlay_24__021982fc.c
/* Queue the Snake flinch state when non-sentinel damage reaction flags arrive. */
#define OV_SELF_021982FC
#include "psz_ov024.h"

void EnemyGurhacia_SnakeAi_OnDamage(EnemyGurhaciaSnakeAi *ai_ctrl, unsigned int unused_a,
                                    unsigned int unused_b, unsigned int reaction_kind)
{
    if (reaction_kind != ENEMY_GURHACIA_HANDLE_NONE_U)
        StageStateMachine_QueueNext(ai_ctrl, ai_ctrl->state_flinch);
}
