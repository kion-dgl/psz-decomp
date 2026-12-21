// FUN_overlay_26__02198934 - readable. matched: src/ov026/FUN_overlay_26__02198934.c
/* Update Usanny wander state: repeat randomized hops until count expires, then return to idle. */
#define OV_SELF_02198934
#include "psz_ov026.h"

void EnemyRioh_UsannyWanderUpdate(EnemyRiohTimedState *state)
{
    if (StageEvent_IsTrackEmpty(state->actor, 0)) {
        EnemyRiohUsannyAi *ai_ctrl = OV_PTR(EnemyRiohUsannyAi *, state->ai_ctrl);
        state->timer--;
        if (state->timer <= 0) {
            ai_ctrl->next_action = 0;
            StageStateMachine_QueueDefault(state->ai_ctrl);
        } else {
            EnemyRiohBaseActor *actor = OV_PTR(EnemyRiohBaseActor *, state->actor);
            unsigned short angle = actor->yaw;
            actor->yaw = angle + (FieldRand_Mod(0x6000) - 0x3000);
            StageEvent_StartTrack(state->actor, 0, 2, ENEMY_RIOH_FX_ONE, 0);
        }
    }
}
