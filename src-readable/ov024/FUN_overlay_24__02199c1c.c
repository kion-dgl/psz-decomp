// FUN_overlay_24__02199c1c - readable. matched: src/ov024/FUN_overlay_24__02199c1c.c
/* Enter Lion breath-attack state and start its attack animation. */
#define OV_SELF_02199C1C
#include "psz_ov024.h"

void EnemyGurhacia_LionBreathState_Enter(EnemyGurhaciaStateBase *state)
{
    StageEvent_StartTrack(state->actor, 0, 4, ENEMY_GURHACIA_FX_ONE, 0);
}
