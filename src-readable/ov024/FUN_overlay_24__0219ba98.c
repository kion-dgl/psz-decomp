// FUN_overlay_24__0219ba98 - readable. matched: src/ov024/FUN_overlay_24__0219ba98.c
/* Enter Hyena idle state: step back along facing, store forward drift velocity, and play anim 0. */
#define OV_SELF_0219BA98
#include "psz_ov024.h"

void EnemyGurhacia_HyenaIdleState_Enter(EnemyGurhaciaLizardAttackState *state)
{
    void *actor = state->actor;
    EnemyGurhaciaVec3 fwd, back_step, drift_vel;
    int scale;

    G8EnemyActor_GetForward(actor, &fwd);
    scale = g_EnemyGurhacia_HyenaIdleParams[0];
    fwd.x = OV024_FX_MUL(fwd.x, scale);
    fwd.y = OV024_FX_MUL(fwd.y, scale);
    fwd.z = OV024_FX_MUL(fwd.z, scale);
    back_step = fwd;
    Math_RotateVecY(&back_step, ENEMY_GURHACIA_ANGLE_HALF);
    EnemyGurhacia_HyenaActor_MoveScaled(actor, &back_step);
    if (fwd.x || fwd.y || fwd.z)
        StageVec3_NormalizeHw(&fwd, &fwd);
    scale = g_EnemyGurhacia_HyenaIdleParams[1];
    drift_vel.x = OV024_FX_MUL(fwd.x, scale);
    drift_vel.y = OV024_FX_MUL(fwd.y, scale);
    drift_vel.z = OV024_FX_MUL(fwd.z, scale);
    state->vel = drift_vel;
    StageEvent_StartTrack(actor, 0, 0, ENEMY_GURHACIA_FX_ONE, 0);
    ColliderList_SetSlotActive(actor, 0, 0);
}
