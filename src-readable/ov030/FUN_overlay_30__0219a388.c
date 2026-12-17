// FUN_overlay_30__0219a388 - readable. matched: src/ov030/FUN_overlay_30__0219a388.c
/* Enter Phobos spawn state: start spawn track 0 and clear phase and timer. */
#define OV_SELF_0219A388
#include "psz_ov030.h"

void EnemyShrine_PhobosSpawnEnter(EnemyShrinePhobosPhaseState *state)
{
    StageEvent_StartTrack(state->actor, 0, 0, ENEMY_SHRINE_FX_ONE, 0);
    state->timer = g_EnemyShrine_ZeroFx;
    state->phase = 0;
}
