// FUN_overlay_24__0219a09c - readable. matched: src/ov024/FUN_overlay_24__0219a09c.c
/* Enter Lion rest state and start the standing rest animation. */
#define OV_SELF_0219A09C
#include "psz_ov024.h"

void EnemyGurhacia_LionRestState_Enter(EnemyGurhaciaStateBase *state)
{
    StageEvent_StartTrack(state->actor, 0, 1, ENEMY_GURHACIA_FX_ONE, 0);
}
