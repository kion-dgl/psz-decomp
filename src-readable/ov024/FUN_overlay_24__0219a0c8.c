// FUN_overlay_24__0219a0c8 - readable. matched: src/ov024/FUN_overlay_24__0219a0c8.c
/* Enter Lizard move state: select fast chase or slow patrol speed based on aggro flag. */
#define OV_SELF_0219A0C8
#include "psz_ov024.h"

void EnemyGurhacia_LizardMoveState_Enter(EnemyGurhaciaLizardMoveState *state)
{
    EnemyGurhaciaActorCommon *actor = OV_PTR(EnemyGurhaciaActorCommon *, state->actor);
    if (actor->ext_extra) {
        StageEvent_StartTrack(actor, 0, 2, ENEMY_GURHACIA_FX_ONE, 0);
        state->move_speed = g_EnemyGurhacia_LizardMoveSpeeds[0];
        state->turn_rate = 864;
    } else {
        StageEvent_StartTrack(actor, 0, 1, ENEMY_GURHACIA_FX_ONE, 0);
        state->move_speed = g_EnemyGurhacia_LizardMoveSpeeds[1];
        state->turn_rate = 288;
    }
}
