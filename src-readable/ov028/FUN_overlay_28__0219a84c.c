// FUN_overlay_28__0219a84c - readable. matched: src/ov028/FUN_overlay_28__0219a84c.c
/* Enter Bolix flinch state by playing animation track 6. */
#define OV_SELF_0219A84C
#include "psz_ov028.h"

void EnemyParu_BolixFlinchEnter(EnemyParuStateBase *state)
{
    StageEvent_StartTrack(state->actor, 0, 6, ENEMY_PARU_FX_ONE, 0);
}
