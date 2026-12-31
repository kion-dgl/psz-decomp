// FUN_overlay_28__02198ed0 - readable. matched: src/ov028/FUN_overlay_28__02198ed0.c
/* Enter Pobomma melee state by playing animation track 7. */
#define OV_SELF_02198ED0
#include "psz_ov028.h"

void EnemyParu_PobommaMeleeEnter(EnemyParuStateBase *state)
{
    StageEvent_StartTrack(state->actor, 0, 7, ENEMY_PARU_FX_ONE, 0);
}
