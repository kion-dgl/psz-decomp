// FUN_overlay_24__02199e54 - readable. matched: src/ov024/FUN_overlay_24__02199e54.c
/* Enter Lion fireball state: start cast animation and clear the attack collider handle. */
#define OV_SELF_02199E54
#include "psz_ov024.h"

void EnemyGurhacia_LionFireballState_Enter(EnemyGurhaciaTwoStepState *state)
{
    StageEvent_StartTrack(state->actor, 0, 3, ENEMY_GURHACIA_FX_ONE, 0);
    state->phase = 0;
    state->aux = OV_INT(g_EnemyGurhacia_InvalidHandle);
}
