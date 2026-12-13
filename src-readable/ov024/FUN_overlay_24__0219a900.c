// FUN_overlay_24__0219a900 - readable. matched: src/ov024/FUN_overlay_24__0219a900.c
/* Enter Lizard attack state: compute lunge velocity toward target and start bite or spit anim. */
#define OV_SELF_0219A900
#include "psz_ov024.h"

void EnemyGurhacia_LizardAttackState_Enter(EnemyGurhaciaLizardAttackState *state)
{
    EnemyGurhaciaVec3 dir;
    EnemyGurhaciaVec3 scaled;
    void *actor = state->actor;
    EnemyGurhaciaLizardAi *ai_ctrl = OV_PTR(EnemyGurhaciaLizardAi *, state->ai_ctrl);
    int move_speed;
    int anim_id;

    if (!StageActor_GetDeltaToTarget(actor, ai_ctrl->target_id, &dir)) {
        StageStateMachine_QueueDefault(ai_ctrl);
        return;
    }
    if (dir.x || dir.y || dir.z)
        StageVec3_NormalizeHw(&dir, &dir);
    move_speed = g_EnemyGurhacia_LizardAttackSpeed;
    scaled.x = OV024_FX_MUL(dir.x, move_speed);
    scaled.y = OV024_FX_MUL(dir.y, move_speed);
    scaled.z = OV024_FX_MUL(dir.z, move_speed);
    state->vel = scaled;
    anim_id = 4;
    if (ai_ctrl->attack_kind == 0)
        anim_id = 5;
    StageEvent_StartTrack(actor, 0, anim_id, ENEMY_GURHACIA_FX_ONE, 0);
}
