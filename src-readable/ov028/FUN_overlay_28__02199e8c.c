// FUN_overlay_28__02199e8c - readable. matched: src/ov028/FUN_overlay_28__02199e8c.c
/* Enter Frunaked death state, disabling hit part 0 and starting death track 10. */
#define OV_SELF_02199E8C
#include "psz_ov028.h"

void EnemyParu_FrunakedDeathEnter(EnemyParuDeathState *state)
{
    void *actor = state->actor;
    G9EnemyPart_SetHitFlag(actor, 0, 0);
    StageEvent_StartTrack(actor, 0, 10, ENEMY_PARU_FX_ONE, 0);
    state->phase = 0;
}
