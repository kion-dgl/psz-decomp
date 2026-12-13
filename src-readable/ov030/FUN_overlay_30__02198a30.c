// FUN_overlay_30__02198a30 - readable. matched: src/ov030/FUN_overlay_30__02198a30.c
/* Enter Eulad flinch state: start flinch track 4. */
#define OV_SELF_02198A30
#include "psz_ov030.h"

void EnemyShrine_EuladFlinchEnter(EnemyShrineStateBase *state)
{
    StageEvent_StartTrack(state->actor, 0, 4, ENEMY_SHRINE_FX_ONE, 0);
}
