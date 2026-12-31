// FUN_overlay_24__02198b50 - readable. matched: src/ov024/FUN_overlay_24__02198b50.c
/* Enter Snake approach state and start the slither-approach animation. */
#define OV_SELF_02198B50
#include "psz_ov024.h"

void EnemyGurhacia_SnakeApproachState_Enter(EnemyGurhaciaStateBase *state)
{
    StageEvent_StartTrack(state->actor, 0, 3, ENEMY_GURHACIA_FX_ONE, 0);
}
