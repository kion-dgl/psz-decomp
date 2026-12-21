// FUN_overlay_30__0219a57c - readable. matched: src/ov030/FUN_overlay_30__0219a57c.c
/* Update Phobos blade-throw state: draw blade on bit 0, launch boomerang on bit 1, and exit on track end. */
#define OV_SELF_0219A57C
#include "psz_ov030.h"

void EnemyShrine_PhobosThrowUpdate(EnemyShrinePhobosThrowState *state)
{
    EnemyShrinePhobosActor *actor = state->actor;
    EnemyShrinePhobosAi *ai = OV_PTR(EnemyShrinePhobosAi *, state->ai_ctrl);

    switch (state->step) {
    case 0:
        if (StageEvent_TestTrackBit(actor, 0, 0)) {
            EnemyShrine_PhobosSetSheathedVisible(actor, 0);
            EnemyShrine_PhobosSetHeldVisible(actor, 1);
            state->step = 1;
        }
        break;
    case 1:
        if (StageEvent_TestTrackBit(actor, 0, 1)) {
            EnemyShrine_PhobosSetSheathedVisible(actor, 0);
            EnemyShrine_PhobosSetHeldVisible(actor, 0);
            EnemyShrine_PhobosBladeLaunch(actor, &actor->pos, actor->yaw, ai->target_id);
            state->step = 2;
        }
        break;
    }
    if (StageEvent_IsTrackEmpty(actor, 0))
        StageStateMachine_QueueDefault(state->ai_ctrl);
}
