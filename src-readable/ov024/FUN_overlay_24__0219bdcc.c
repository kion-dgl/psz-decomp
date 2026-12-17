// FUN_overlay_24__0219bdcc - readable. matched: src/ov024/FUN_overlay_24__0219bdcc.c
/* Update Hyena lunge state: steer toward target, slide while bit 1 is active, and exit at end. */
#define OV_SELF_0219BDCC
#include "psz_ov024.h"

void EnemyGurhacia_HyenaLungeState_Update(EnemyGurhaciaDualVecState *state)
{
    void *actor = state->actor;
    void *ai_ctrl = state->ai_ctrl;
    EnemyGurhacia_HyenaActor_SteerScaled(actor, &state->turn_vel);
    if (EnemyGurhacia_HyenaActor_IsMoveBit1Set(actor) == 1)
        EnemyGurhacia_HyenaActor_MoveScaled(actor, &state->move_vel);
    if (StageEvent_IsTrackEnding(actor, 0))
        StageStateMachine_QueueDefault(ai_ctrl);
}
