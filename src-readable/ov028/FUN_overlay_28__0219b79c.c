// FUN_overlay_28__0219b79c - readable. matched: src/ov028/FUN_overlay_28__0219b79c.c
/* Enter Izmaela flinch state by playing animation track 8. */
#define OV_SELF_0219B79C
#include "psz_ov028.h"

void EnemyParu_IzmaelaFlinchEnter(EnemyParuStateBase *state)
{
    StageEvent_StartTrack(state->actor, 0, 8, ENEMY_PARU_FX_ONE, 0);
}
