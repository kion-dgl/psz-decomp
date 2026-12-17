// FUN_overlay_24__02199c98 - readable. matched: src/ov024/FUN_overlay_24__02199c98.c
/* Enter Lion flinch state and start the hit-reaction animation. */
#define OV_SELF_02199C98
#include "psz_ov024.h"

void EnemyGurhacia_LionFlinchState_Enter(EnemyGurhaciaStateBase *state)
{
    StageEvent_StartTrack(state->actor, 0, 7, ENEMY_GURHACIA_FX_ONE, 0);
}
