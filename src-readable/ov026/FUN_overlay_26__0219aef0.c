// FUN_overlay_26__0219aef0 - readable. matched: src/ov026/FUN_overlay_26__0219aef0.c
/* Enter Stagg death state: disable hit flag, start death animation, and reset phase. */
#define OV_SELF_0219AEF0
#include "psz_ov026.h"

void EnemyRioh_StaggDeathEnter(EnemyRiohTimedState *state)
{
    void *actor = state->actor;
    G9EnemyPart_SetHitFlag(actor, 0, 0);
    StageEvent_StartTrack(actor, 0, 8, ENEMY_RIOH_FX_ONE, 0);
    state->timer = 0;
}
