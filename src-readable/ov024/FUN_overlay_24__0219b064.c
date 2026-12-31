// FUN_overlay_24__0219b064 - readable. matched: src/ov024/FUN_overlay_24__0219b064.c
/* Enter Vulture flinch state and start the hit-reaction animation. */
#define OV_SELF_0219B064
#include "psz_ov024.h"

void EnemyGurhacia_VultureFlinchState_Enter(EnemyGurhaciaStateBase *state)
{
    StageEvent_StartTrack(state->actor, 0, 3, ENEMY_GURHACIA_FX_ONE, 0);
}
