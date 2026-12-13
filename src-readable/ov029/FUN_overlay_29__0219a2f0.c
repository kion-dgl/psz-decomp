// FUN_overlay_29__0219a2f0 - readable. matched: src/ov029/FUN_overlay_29__0219a2f0.c
/* Enter Arkzein approach state: reset alignment flag and start walk track. */
#define OV_SELF_0219A2F0
#include "psz_ov029.h"

void EnemyArca_ArkzeinApproachEnter(EnemyArcaTimedState *state)
{
    state->timer = 0;
    StageEvent_StartTrack(state->actor, 0, 1, ENEMY_ARCA_FX_ONE, 0);
}
