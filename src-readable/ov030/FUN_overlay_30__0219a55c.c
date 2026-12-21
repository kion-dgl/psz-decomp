// FUN_overlay_30__0219a55c - readable. matched: src/ov030/FUN_overlay_30__0219a55c.c
/* Enter Phobos blade-throw state: start throw track 7 and reset step counter. */
#define OV_SELF_0219A55C
#include "psz_ov030.h"

void EnemyShrine_PhobosThrowEnter(EnemyShrinePhobosThrowState *state)
{
    StageEvent_StartTrack(state->actor, 0, 7, ENEMY_SHRINE_FX_ONE, 0);
    state->step = 0;
}
