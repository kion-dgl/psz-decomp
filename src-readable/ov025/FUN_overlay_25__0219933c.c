// FUN_overlay_25__0219933c - readable. matched: src/ov025/FUN_overlay_25__0219933c.c
/* Enter the Seal chase state: start locomotion animation and reset chase timer. */
#define OV_SELF_0219933C
#include "psz_ov025.h"

void EnemyOzette_SealChaseEnter(EnemyOzetteTimedState *state)
{
    StageEvent_StartTrack(state->actor, 0, 2, ENEMY_OZETTE_FX_ONE, 0);
    state->timer = 0;
}
