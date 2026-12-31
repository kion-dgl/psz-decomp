// FUN_overlay_24__021983bc - readable. matched: src/ov024/FUN_overlay_24__021983bc.c
/* Enter Snake idle state: start idle animation, disable hitbox, and roll a wait timer. */
#define OV_SELF_021983BC
#include "psz_ov024.h"

void EnemyGurhacia_SnakeIdleState_Enter(EnemyGurhaciaTimerState *state)
{
    void *actor = state->actor;
    unsigned long long rng_next;
    StageEvent_StartTrack(actor, 0, 0, ENEMY_GURHACIA_FX_ONE, 0);
    ColliderList_SetSlotActive(actor, 0, 0);
    OV024_RNG_ADVANCE(rng_next);
    state->value = OV_INT((OV024_RNG_BOUND(rng_next, 21ull) + 10u) << 12);
}
