// FUN_overlay_29__02198218 - readable. matched: src/ov029/FUN_overlay_29__02198218.c
/* Enter Finjer death state: disable hit flag, start death track, and reset phase. */
#define OV_SELF_02198218
#include "psz_ov029.h"

void EnemyArca_FinjerDeathEnter(EnemyArcaTimedState *state)
{
    void *actor = state->actor;
    G9EnemyPart_SetHitFlag(actor, 0, 0);
    StageEvent_StartTrack(actor, 0, 8, ENEMY_ARCA_FX_ONE, 0);
    state->timer = 0;
}
