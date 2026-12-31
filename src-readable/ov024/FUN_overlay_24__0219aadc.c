// FUN_overlay_24__0219aadc - readable. matched: src/ov024/FUN_overlay_24__0219aadc.c
/* Enter Lizard taunt state and start the idle-lookout animation. */
#define OV_SELF_0219AADC
#include "psz_ov024.h"

void EnemyGurhacia_LizardTauntState_Enter(EnemyGurhaciaStateBase *state)
{
    StageEvent_StartTrack(state->actor, 0, 3, ENEMY_GURHACIA_FX_ONE, 0);
}
