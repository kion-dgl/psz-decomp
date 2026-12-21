// FUN_overlay_27__02199554 - readable. matched: src/ov027/FUN_overlay_27__02199554.c
/* Enter the Armadillo curl-up state by starting track 5. */
#define OV_SELF_02199554
#include "psz_ov027.h"

void EnemyMakara_ArmadilloCurlUpEnter(EnemyMakaraStateBase *state)
{
    StageEvent_StartTrack(state->actor, 0, 5, ENEMY_MAKARA_FX_ONE, 0);
}
