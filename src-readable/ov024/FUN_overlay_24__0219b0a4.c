// FUN_overlay_24__0219b0a4 - readable. matched: src/ov024/FUN_overlay_24__0219b0a4.c
/* Enter Vulture death-retreat state: compute knockback away from attacker and start death anim. */
#define OV_SELF_0219B0A4
#include "psz_ov024.h"

void EnemyGurhacia_VultureRetreatState_Enter(EnemyGurhaciaVultureRetreatState *state)
{
    void *actor = state->actor;
    EnemyGurhaciaVultureAi *ai_ctrl = OV_PTR(EnemyGurhaciaVultureAi *, state->ai_ctrl);
    int target_id = ai_ctrl->target_id;
    int speed;
    EnemyGurhaciaVec3 dir;
    EnemyGurhaciaVec3 retreat_vel;

    dir.x = 0;
    dir.y = 0;
    dir.z = 0;
    if (StageActor_GetDeltaToTarget(actor, target_id, &dir) == 1) {
        if (dir.x || dir.y || dir.z)
            StageVec3_NormalizeHw(&dir, &dir);
        Math_RotateVecY(&dir, ENEMY_GURHACIA_ANGLE_HALF);
    }
    speed = g_EnemyGurhacia_VultureRetreatSpeed;
    retreat_vel.x = OV024_FX_MUL(dir.x, speed);
    retreat_vel.y = OV024_FX_MUL(dir.y, speed);
    retreat_vel.z = OV024_FX_MUL(dir.z, speed);
    state->retreat_vel = retreat_vel;
    G9EnemyPart_SetHitFlag(actor, 0, 0);
    StageEvent_StartTrack(actor, 0, 4, ENEMY_GURHACIA_FX_ONE, 0);
    state->phase = 0;
}
