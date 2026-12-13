// FUN_overlay_27__0219a4ec - readable. matched: src/ov027/FUN_overlay_27__0219a4ec.c
/* Enter the Mole claw-slash attack: reset timer and play track 4. */
#define OV_SELF_0219A4EC
#include "psz_ov027.h"

void EnemyMakara_MoleClawEnter(EnemyMakaraTimedState *state)
{
    state->phase = 0;
    StageEvent_StartTrack(state->actor, 0, 4, ENEMY_MAKARA_FX_ONE, 0);
}
