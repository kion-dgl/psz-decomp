// FUN_overlay_24__0219a664 - readable. matched: src/ov024/FUN_overlay_24__0219a664.c
/* Handle Lizard damage: queue flinch, set aggro flag, and clear target on confuse hit. */
#define OV_SELF_0219A664
#include "psz_ov024.h"

void EnemyGurhacia_LizardAi_OnDamage(EnemyGurhaciaLizardAi *ai_ctrl, const signed char *hit_rec)
{
    EnemyGurhaciaActorCommon *actor;
    StageStateMachine_QueueNext(ai_ctrl, ai_ctrl->state_flinch);
    actor = OV_PTR(EnemyGurhaciaActorCommon *, ai_ctrl->actor);
    actor->ext_extra = 1;
    if (hit_rec[12] == 3)
        ai_ctrl->target_id = ENEMY_GURHACIA_HANDLE_NONE;
}
