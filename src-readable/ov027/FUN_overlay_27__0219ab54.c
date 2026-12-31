// FUN_overlay_27__0219ab54 - readable. matched: src/ov027/FUN_overlay_27__0219ab54.c
/* Construct the Bat AI controller and allocate all five child states. */
#define OV_SELF_0219AB54
#include "psz_ov027.h"

void *EnemyMakara_BatAiCtor(EnemyMakaraBatAi *ai)
{
    void *state;
    StageStateHost_CtorA(ai);
    ai->vtable = g_EnemyMakara_BatAiVtable;
    ai->state_spawn = 0;
    ai->state_swoop = 0;
    ai->state_death = 0;
    ai->state_flinch = 0;
    ai->state_hover = 0;
    ai->target_handle = ENEMY_MAKARA_HANDLE_NONE;
    ai->just_swooped = 0;
    state = psz_new(12);
    if (state)
        state = EnemyMakara_BatSpawnStateCtor(state);
    ai->state_spawn = state;
    state = psz_new(24);
    if (state)
        state = EnemyMakara_BatSwoopStateCtor(state);
    ai->state_swoop = state;
    state = psz_new(12);
    if (state)
        state = EnemyMakara_BatFlinchStateCtor(state);
    ai->state_flinch = state;
    state = psz_new(28);
    if (state)
        state = EnemyMakara_BatDeathStateCtor(state);
    ai->state_death = state;
    state = psz_new(48);
    if (state)
        state = EnemyMakara_BatHoverStateCtor(state);
    ai->state_hover = state;
    return ai;
}
