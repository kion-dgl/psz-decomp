// FUN_overlay_27__0219afb0 - readable. matched: src/ov027/FUN_overlay_27__0219afb0.c
/* Enter the Bat flinch state by starting track 3. */
#define OV_SELF_0219AFB0
#include "psz_ov027.h"

void EnemyMakara_BatFlinchEnter(EnemyMakaraStateBase *state)
{
    StageEvent_StartTrack(state->actor, 0, 3, ENEMY_MAKARA_FX_ONE, 0);
}
