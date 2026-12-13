// FUN_overlay_26__021989a0 - readable. matched: src/ov026/FUN_overlay_26__021989a0.c
/* Enter Usanny idle state: play idle animation and pick a randomized fixed-point wait duration. */
#define OV_SELF_021989A0
#include "psz_ov026.h"

void EnemyRioh_UsannyIdleEnter(EnemyRiohTimedState *state)
{
    StageEvent_StartTrack(state->actor, 0, 1, ENEMY_RIOH_FX_ONE, 0);
    state->timer = OV_S32((FieldRand_Mod(31) + 30) << 12);
}
