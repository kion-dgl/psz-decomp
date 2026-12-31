// FUN_overlay_26__021983a0 - readable. matched: src/ov026/FUN_overlay_26__021983a0.c
/* Update Usanny chase state: check attack range/angle on hop finish or continue hopping toward target. */
#define OV_SELF_021983A0
#include "psz_ov026.h"

void EnemyRioh_UsannyChaseUpdate(EnemyRiohTimedState *state)
{
    EnemyRiohVec3 pos, target_pos, diff;
    int threshold;
    EnemyRiohBaseActor *actor;
    EnemyRiohUsannyAi *ai_ctrl;
    if (StageEvent_IsTrackEmpty(state->actor, 0)) {
        unsigned short angle;
        ai_ctrl = OV_PTR(EnemyRiohUsannyAi *, state->ai_ctrl);
        actor = OV_PTR(EnemyRiohBaseActor *, state->actor);
        pos = actor->pos;
        if (EnemyRioh_UsannyAiGetTargetPos(ai_ctrl, &target_pos) == 1) {
            diff.x = target_pos.x - pos.x;
            diff.y = target_pos.y - pos.y;
            diff.z = target_pos.z - pos.z;
            angle = EnemyRioh_UsannyCalcHeadingDiff(actor, &diff);
            Fx32_MulToDst(&threshold, &g_EnemyRioh_UsannyChaseRange, &g_EnemyRioh_UsannyChaseRange);
            if (OV026_IS_TRUE(ov026_fx_mul(diff.z, diff.z) + (ov026_fx_mul(diff.x, diff.x) + ov026_fx_mul(diff.y, diff.y)) < threshold) && angle < 0x5555) {
                ai_ctrl->next_action = 1;
                StageStateMachine_QueueDefault(state->ai_ctrl);
                return;
            }
        }
        state->timer -= 1;
        if (state->timer <= 0) {
            ai_ctrl->next_action = 0;
            StageStateMachine_QueueDefault(state->ai_ctrl);
        } else {
            EnemyRioh_UsannyTurnToward(actor, &target_pos, 0x3c00, EnemyRioh_UsannyChaseTurnOffset(state));
            StageEvent_StartTrack(actor, 0, 2, ENEMY_RIOH_FX_ONE, 0);
        }
    }
}
