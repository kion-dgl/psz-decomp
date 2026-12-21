// FUN_overlay_24__0219a8a4 - readable. matched: src/ov024/FUN_overlay_24__0219a8a4.c
/* Enter Lizard idle state: start idle animation and disable active attack hitbox. */
#define OV_SELF_0219A8A4
#include "psz_ov024.h"

void EnemyGurhacia_LizardIdleState_Enter(EnemyGurhaciaStateBase *state)
{
    void *actor = state->actor;
    StageEvent_StartTrack(actor, 0, 0, ENEMY_GURHACIA_FX_ONE, 0);
    ColliderList_SetSlotActive(actor, 0, 0);
}
