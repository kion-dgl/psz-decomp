// FUN_overlay_24__02199a14 - readable. matched: src/ov024/FUN_overlay_24__02199a14.c
/* Enter Lion walk state and start the walk cycle animation. */
#define OV_SELF_02199A14
#include "psz_ov024.h"

void EnemyGurhacia_LionWalkState_Enter(EnemyGurhaciaStateBase *state)
{
    StageEvent_StartTrack(state->actor, 0, 2, ENEMY_GURHACIA_FX_ONE, 0);
}
