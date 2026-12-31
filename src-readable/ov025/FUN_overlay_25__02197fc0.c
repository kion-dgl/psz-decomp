// FUN_overlay_25__02197fc0 - readable. matched: src/ov025/FUN_overlay_25__02197fc0.c
/* Enter the Roc death state: disable hit flag, start death animation, and reset phase. */
#define OV_SELF_02197FC0
#include "psz_ov025.h"

void EnemyOzette_RocDeathEnter(EnemyOzetteTimedState *state)
{
    void *actor = state->actor;
    G9EnemyPart_SetHitFlag(actor, 0, 0);
    StageEvent_StartTrack(actor, 0, 6, ENEMY_OZETTE_FX_ONE, 0);
    state->timer = 0;
}
