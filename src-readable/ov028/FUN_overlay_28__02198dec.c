// FUN_overlay_28__02198dec - readable. matched: src/ov028/FUN_overlay_28__02198dec.c
/* Enter Pobomma flinch state by playing animation track 5. */
#define OV_SELF_02198DEC
#include "psz_ov028.h"

void EnemyParu_PobommaFlinchEnter(EnemyParuStateBase *state)
{
    StageEvent_StartTrack(state->actor, 0, 5, ENEMY_PARU_FX_ONE, 0);
}
