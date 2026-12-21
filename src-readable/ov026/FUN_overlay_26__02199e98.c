// FUN_overlay_26__02199e98 - readable. matched: src/ov026/FUN_overlay_26__02199e98.c
/* Enter Hildegigas death state: disable hit flag, start death animation, and reset phase. */
#define OV_SELF_02199E98
#include "psz_ov026.h"

void EnemyRioh_HildegigasDeathEnter(EnemyRiohTimedState *state)
{
    void *actor = state->actor;
    G9EnemyPart_SetHitFlag(actor, 0, 0);
    StageEvent_StartTrack(actor, 0, 8, ENEMY_RIOH_FX_ONE, 0);
    state->timer = 0;
}
