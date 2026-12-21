// FUN_overlay_24__02198680 - readable. matched: src/ov024/FUN_overlay_24__02198680.c
/* Enter Snake flinch state and start the hit-reaction animation. */
#define OV_SELF_02198680
#include "psz_ov024.h"

void EnemyGurhacia_SnakeFlinchState_Enter(EnemyGurhaciaStateBase *state)
{
    StageEvent_StartTrack(state->actor, 0, 8, ENEMY_GURHACIA_FX_ONE, 0);
}
