// FUN_overlay_28__0219a88c - readable. matched: src/ov028/FUN_overlay_28__0219a88c.c
/* Enter Bolix death state, disabling both hit parts and starting death track 7. */
#define OV_SELF_0219A88C
#include "psz_ov028.h"

void EnemyParu_BolixDeathEnter(EnemyParuDeathState *state)
{
    void *actor = state->actor;
    G9EnemyPart_SetHitFlag(actor, 0, 0);
    G9EnemyPart_SetHitFlag(actor, 1, 0);
    StageEvent_StartTrack(actor, 0, 7, ENEMY_PARU_FX_ONE, 0);
    state->phase = 0;
}
