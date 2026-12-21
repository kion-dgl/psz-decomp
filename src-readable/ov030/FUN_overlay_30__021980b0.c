// FUN_overlay_30__021980b0 - readable. matched: src/ov030/FUN_overlay_30__021980b0.c
/* Enter Eulid flinch state: start flinch animation track 6. */
#define OV_SELF_021980B0
#include "psz_ov030.h"

void EnemyShrine_EulidFlinchEnter(EnemyShrineStateBase *state)
{
    StageEvent_StartTrack(state->actor, 0, 6, ENEMY_SHRINE_FX_ONE, 0);
}
