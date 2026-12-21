// FUN_overlay_26__0219957c - readable. matched: src/ov026/FUN_overlay_26__0219957c.c
/* Enter Reyhound death state: disable hit flag, start death animation, and reset phase. */
#define OV_SELF_0219957C
#include "psz_ov026.h"

void EnemyRioh_ReyhoundDeathEnter(EnemyRiohTimedState *state)
{
    void *actor = state->actor;
    G9EnemyPart_SetHitFlag(actor, 0, 0);
    StageEvent_StartTrack(actor, 0, 7, ENEMY_RIOH_FX_ONE, 0);
    state->timer = 0;
}
