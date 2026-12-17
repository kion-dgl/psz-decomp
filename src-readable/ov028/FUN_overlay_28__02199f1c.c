// FUN_overlay_28__02199f1c - readable. matched: src/ov028/FUN_overlay_28__02199f1c.c
/* Enter Frunaked turn-wait state by playing animation track 2. */
#define OV_SELF_02199F1C
#include "psz_ov028.h"

void EnemyParu_FrunakedTurnWaitEnter(EnemyParuStateBase *state)
{
    StageEvent_StartTrack(state->actor, 0, 2, ENEMY_PARU_FX_ONE, 0);
}
