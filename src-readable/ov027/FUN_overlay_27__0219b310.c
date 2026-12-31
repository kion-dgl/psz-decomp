// FUN_overlay_27__0219b310 - readable. matched: src/ov027/FUN_overlay_27__0219b310.c
/* Enter the Mole spin-guard state: play guard intro track 6 and reset state fields. */
#define OV_SELF_0219B310
#include "psz_ov027.h"

void EnemyMakara_MoleGuardEnter(EnemyMakaraMoleGuardState *state)
{
    state->timer = 0;
    state->phase = 0;
    StageEvent_StartTrack(state->actor, 0, 6, ENEMY_MAKARA_FX_ONE, 0);
    state->aligned = 0;
}
