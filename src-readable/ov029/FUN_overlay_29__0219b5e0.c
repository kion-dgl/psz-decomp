// FUN_overlay_29__0219b5e0 - readable. matched: src/ov029/FUN_overlay_29__0219b5e0.c
/* Enter Arkzein charge state: reset rush phase counters and start windup track. */
#define OV_SELF_0219B5E0
#include "psz_ov029.h"

void EnemyArca_ArkzeinChargeEnter(EnemyArcaArkzeinChargeState *state)
{
    state->phase = 0;
    state->rush_cycles = 0;
    StageEvent_StartTrack(state->actor, 0, 3, ENEMY_ARCA_FX_ONE, 0);
}
