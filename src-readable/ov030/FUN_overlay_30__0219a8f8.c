// FUN_overlay_30__0219a8f8 - readable. matched: src/ov030/FUN_overlay_30__0219a8f8.c
/* Enter Phobos approach state: start float-move track 2. */
#define OV_SELF_0219A8F8
#include "psz_ov030.h"

void EnemyShrine_PhobosApproachEnter(EnemyShrineStateBase *state)
{
    StageEvent_StartTrack(state->actor, 0, 2, ENEMY_SHRINE_FX_ONE, 0);
}
