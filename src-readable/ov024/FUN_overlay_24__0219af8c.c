// FUN_overlay_24__0219af8c - readable. matched: src/ov024/FUN_overlay_24__0219af8c.c
/* Enter Vulture swoop-attack state: aim move and turn velocities at the target and play anim 2. */
#define OV_SELF_0219AF8C
#include "psz_ov024.h"

void EnemyGurhacia_VultureAttackState_Enter(EnemyGurhaciaDualVecState *state)
{
    EnemyGurhaciaVec3 dir;
    EnemyGurhaciaVec3 move_vel;
    EnemyGurhaciaVec3 turn_vel;
    EnemyGurhaciaVultureAi *ai_ctrl = OV_PTR(EnemyGurhaciaVultureAi *, state->ai_ctrl);
    void *actor = state->actor;

    if (!StageActor_GetDeltaToTarget(actor, ai_ctrl->target_id, &dir))
        StageStateMachine_QueueDefault(ai_ctrl);
    else {
        if (dir.x || dir.y || dir.z)
            StageVec3_NormalizeHw(&dir, &dir);
        CurveVec3_ScaleFx32(&move_vel, &dir, &g_EnemyGurhacia_VultureAttackMoveSpeed);
        state->move_vel = move_vel;
        CurveVec3_ScaleFx32(&turn_vel, &dir, &g_EnemyGurhacia_VultureAttackTurnSpeed);
        state->turn_vel = turn_vel;
        StageEvent_StartTrack(actor, 0, 2, ENEMY_GURHACIA_FX_ONE, 0);
    }
}
