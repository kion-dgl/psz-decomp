// FUN_overlay_27__021995ec - readable. matched: src/ov027/FUN_overlay_27__021995ec.c
/* Enter the Armadillo flinch state by starting track 3. */
#define OV_SELF_021995EC
#include "psz_ov027.h"

void EnemyMakara_ArmadilloFlinchEnter(EnemyMakaraStateBase *state)
{
    StageEvent_StartTrack(state->actor, 0, 3, ENEMY_MAKARA_FX_ONE, 0);
}
