// FUN_overlay_25__0219961c - readable. matched: src/ov025/FUN_overlay_25__0219961c.c
/* Enter the Seal breath attack state: play breath animation and reset phase. */
#define OV_SELF_0219961C
#include "psz_ov025.h"

void EnemyOzette_SealBreathEnter(EnemyOzetteTimedState *state)
{
    StageEvent_StartTrack(state->actor, 0, 4, ENEMY_OZETTE_FX_ONE, 0);
    state->timer = 0;
}
