// FUN_overlay_30__0219a484 - readable. matched: src/ov030/FUN_overlay_30__0219a484.c
/* Enter Phobos close-bash state: start bash track 6 and reset phase and timer. */
#define OV_SELF_0219A484
#include "psz_ov030.h"

void EnemyShrine_PhobosBashEnter(EnemyShrinePhobosPhaseState *state)
{
    StageEvent_StartTrack(state->actor, 0, 6, ENEMY_SHRINE_FX_ONE, 0);
    state->timer = g_EnemyShrine_ZeroFx;
    state->phase = 0;
}
