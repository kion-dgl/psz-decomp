// FUN_overlay_24__0219be24 - readable. matched: src/ov024/FUN_overlay_24__0219be24.c
/* Enter Hyena flinch state and start the hit-reaction animation. */
#define OV_SELF_0219BE24
#include "psz_ov024.h"

void EnemyGurhacia_HyenaFlinchState_Enter(EnemyGurhaciaStateBase *state)
{
    StageEvent_StartTrack(state->actor, 0, 6, ENEMY_GURHACIA_FX_ONE, 0);
}
