// FUN_overlay_27__0219bd9c - readable. matched: src/ov027/FUN_overlay_27__0219bd9c.c
/* Update the Tiger lunge-attack state: steer, move while lunge flag is set, and exit on track end. */
#define OV_SELF_0219BD9C
#include "psz_ov027.h"

void EnemyMakara_TigerLungeUpdate(EnemyMakaraTigerMoveState *state)
{
    void *actor = state->actor;
    void *ai = state->ai_ctrl;
    EnemyMakara_TigerSteerByDir(actor, &state->steer_vel);
    if (EnemyMakara_TigerHasFlagBit1(actor) == 1)
        EnemyMakara_TigerMoveByDir(actor, &state->move_vel);
    if (StageEvent_IsTrackEnding(actor, 0))
        StageStateMachine_QueueDefault(ai);
}
