// FUN_overlay_24__0219aa0c - readable. matched: src/ov024/FUN_overlay_24__0219aa0c.c
/* Enter Lizard flinch state and start the hit-reaction animation. */
#define OV_SELF_0219AA0C
#include "psz_ov024.h"

void EnemyGurhacia_LizardFlinchState_Enter(EnemyGurhaciaStateBase *state)
{
    StageEvent_StartTrack(state->actor, 0, 6, ENEMY_GURHACIA_FX_ONE, 0);
}
