// FUN_overlay_28__02199e4c - readable. matched: src/ov028/FUN_overlay_28__02199e4c.c
/* Enter Frunaked flinch state by playing animation track 9. */
#define OV_SELF_02199E4C
#include "psz_ov028.h"

void EnemyParu_FrunakedFlinchEnter(EnemyParuStateBase *state)
{
    StageEvent_StartTrack(state->actor, 0, 9, ENEMY_PARU_FX_ONE, 0);
}
