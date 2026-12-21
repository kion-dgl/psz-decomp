// FUN_overlay_26__0219ae48 - readable. matched: src/ov026/FUN_overlay_26__0219ae48.c
/* Update Stagg attack state: steer, step when bit 1 is active, finish on anim end, or fire inline. */
#define OV_SELF_0219AE48
#include "psz_ov026.h"

void EnemyRioh_StaggAttackUpdate(EnemyRiohMoveState *state)
{
    void *actor = state->actor;
    void *ai_ctrl = state->ai_ctrl;
    EnemyRioh_StaggSteerMove(actor, &state->steer_vel);
    if (EnemyRioh_StaggHasEventBit1(actor) == 1)
        EnemyRioh_StaggStepMove(actor, &state->step_vel);
    if (StageEvent_IsTrackEnding(actor, 0))
        StageStateMachine_QueueDefault(ai_ctrl);
    if (EnemyRioh_StaggCanFireInline(actor) == 1)
        EnemyRioh_StaggFireIceShot(actor);
}
