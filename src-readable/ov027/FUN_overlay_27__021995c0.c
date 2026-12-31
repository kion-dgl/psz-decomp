// FUN_overlay_27__021995c0 - readable. matched: src/ov027/FUN_overlay_27__021995c0.c
/* Enter the Armadillo idle state by starting track 1. */
#define OV_SELF_021995C0
#include "psz_ov027.h"

void EnemyMakara_ArmadilloIdleEnter(EnemyMakaraStateBase *state)
{
    StageEvent_StartTrack(state->actor, 0, 1, ENEMY_MAKARA_FX_ONE, 0);
}
