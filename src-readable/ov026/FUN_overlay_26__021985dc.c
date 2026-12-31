// FUN_overlay_26__021985dc - readable. matched: src/ov026/FUN_overlay_26__021985dc.c
/* Enter Usanny attack state: snapshot target position (or zero vector) and start attack animation 3. */
#define OV_SELF_021985DC
#include "psz_ov026.h"

void EnemyRioh_UsannyAttackEnter(EnemyRiohTargetState *state)
{
    if (!EnemyRioh_UsannyAiGetTargetPos(state->ai_ctrl, &state->target_pos))
        state->target_pos = g_EnemyRioh_ZeroVec3;
    StageEvent_StartTrack(state->actor, 0, 3, ENEMY_RIOH_FX_ONE, 0);
}
