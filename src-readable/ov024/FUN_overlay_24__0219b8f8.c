// FUN_overlay_24__0219b8f8 - readable. matched: src/ov024/FUN_overlay_24__0219b8f8.c
/* Queue the Hyena flinch state when non-sentinel damage reaction flags arrive. */
#define OV_SELF_0219B8F8
#include "psz_ov024.h"

void EnemyGurhacia_HyenaAi_OnDamage(EnemyGurhaciaHyenaAi *ai_ctrl, unsigned int unused_a,
                                    unsigned int unused_b, unsigned int reaction_kind)
{
    if (reaction_kind != ENEMY_GURHACIA_HANDLE_NONE_U)
        StageStateMachine_QueueNext(ai_ctrl, ai_ctrl->state_flinch);
}
