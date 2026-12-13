// FUN_overlay_24__02199d64 - readable. matched: src/ov024/FUN_overlay_24__02199d64.c
/* Enter Lion roar state: start windup animation and reset phase and elapsed timer. */
#define OV_SELF_02199D64
#include "psz_ov024.h"

void EnemyGurhacia_LionRoarState_Enter(EnemyGurhaciaTwoStepState *state)
{
    StageEvent_StartTrack(state->actor, 0, 5, ENEMY_GURHACIA_FX_ONE, 0);
    state->phase = 0;
    state->aux = 0;
}
