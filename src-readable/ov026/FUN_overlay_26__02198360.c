// FUN_overlay_26__02198360 - readable. matched: src/ov026/FUN_overlay_26__02198360.c
/* Enter Usanny chase state: turn toward target with zigzag offset, start hop animation, and set hop count. */
#define OV_SELF_02198360
#include "psz_ov026.h"

void EnemyRioh_UsannyChaseEnter(EnemyRiohTimedState *state)
{
    EnemyRiohVec3 target_pos;
    void *actor = state->actor;
    if (EnemyRioh_UsannyAiGetTargetPos(state->ai_ctrl, &target_pos) == 1) {
        unsigned int offset = EnemyRioh_UsannyChaseTurnOffset(state);
        EnemyRioh_UsannyTurnToward(actor, &target_pos, 15360, offset);
    }
    StageEvent_StartTrack(actor, 0, 2, ENEMY_RIOH_FX_ONE, 0);
    state->timer = 4;
}
