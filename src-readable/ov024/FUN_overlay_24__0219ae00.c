// FUN_overlay_24__0219ae00 - readable. matched: src/ov024/FUN_overlay_24__0219ae00.c
/* Record the lethal attacker ID, queue Vulture retreat-death state, and lock the AI. */
#define OV_SELF_0219AE00
#include "psz_ov024.h"

void EnemyGurhacia_VultureAi_OnDeath(EnemyGurhaciaVultureAi *ai_ctrl, const int *hit_rec)
{
    ai_ctrl->target_id = *hit_rec;
    StageStateMachine_QueueNext(ai_ctrl, ai_ctrl->state_death);
    ai_ctrl->host_flags |= 1u;
}
