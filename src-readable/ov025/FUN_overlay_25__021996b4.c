// FUN_overlay_25__021996b4 - readable. matched: src/ov025/FUN_overlay_25__021996b4.c
/* Enter the Seal spin-dash attack state: start spin animation and reset phase and timer. */
#define OV_SELF_021996B4
#include "psz_ov025.h"

void EnemyOzette_SealSpinDashEnter(EnemyOzetteTimedState *state)
{
    StageEvent_StartTrack(state->actor, 0, 3, ENEMY_OZETTE_FX_ONE, 0);
    state->timer = 0;
    state->extra = 0;
}
