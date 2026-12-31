// FUN_overlay_25__02198ae8 - readable. matched: src/ov025/FUN_overlay_25__02198ae8.c
/* Enter the Seal idle state: play idle animation and pick a randomized wait duration. */
#define OV_SELF_02198AE8
#include "psz_ov025.h"

void EnemyOzette_SealIdleEnter(EnemyOzetteTimedState *state)
{
    void *actor = state->actor;
    StageEvent_StartTrack(actor, 0, 1, ENEMY_OZETTE_FX_ONE, 0);
    state->timer = (StageActor_RandRange(actor, 30) + 30) << 12;
    state->extra = 0;
}
