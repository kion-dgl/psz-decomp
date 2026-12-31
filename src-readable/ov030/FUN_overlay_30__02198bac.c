// FUN_overlay_30__02198bac - readable. matched: src/ov030/FUN_overlay_30__02198bac.c
/* Enter Eulad strafe state: start hover track 2, pick strafe heading, and roll cycle count. */
#define OV_SELF_02198BAC
#include "psz_ov030.h"

void EnemyShrine_EuladStrafeEnter(EnemyShrineEuladStrafeState *state)
{
    StageEvent_StartTrack(state->actor, 0, 2, ENEMY_SHRINE_FX_ONE, 0);
    EnemyShrine_EuladStrafePickDir(state);
    state->cycles_left = FieldRand_Mod(2) + 1;
    state->elapsed = g_EnemyShrine_ZeroFx;
}
