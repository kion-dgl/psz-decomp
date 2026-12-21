// FUN_overlay_24__0219af30 - readable. matched: src/ov024/FUN_overlay_24__0219af30.c
/* Enter Vulture idle state: start hover animation and disable attack hitbox. */
#define OV_SELF_0219AF30
#include "psz_ov024.h"

void EnemyGurhacia_VultureIdleState_Enter(EnemyGurhaciaStateBase *state)
{
    void *actor = state->actor;
    StageEvent_StartTrack(actor, 0, 0, ENEMY_GURHACIA_FX_ONE, 0);
    ColliderList_SetSlotActive(actor, 0, 0);
}
