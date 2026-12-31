// FUN_overlay_27__02199d1c - readable. matched: src/ov027/FUN_overlay_27__02199d1c.c
/* Construct the Mole AI controller and allocate all nine child states. */
#define OV_SELF_02199D1C
#include "psz_ov027.h"

void *EnemyMakara_MoleAiCtor(EnemyMakaraMoleAi *ai)
{
    void *state;
    StageStateHost_CtorA(ai);
    ai->vtable = g_EnemyMakara_MoleAiVtable;
    ai->state_emerge = 0;
    ai->state_burrow = 0;
    ai->state_chase = 0;
    ai->state_claw = 0;
    ai->state_rock = 0;
    ai->state_guard = 0;
    ai->state_flinch = 0;
    ai->state_death = 0;
    ai->next_action = 0;
    ai->target_handle = ENEMY_MAKARA_HANDLE_NONE;
    ai->ai_flags = 0;
    ai->alert_flag = 0;
    state = psz_new(12);
    if (state)
        state = EnemyMakara_MoleEmergeStateCtor(state);
    ai->state_emerge = state;
    state = psz_new(32);
    if (state)
        state = EnemyMakara_MoleBurrowStateCtor(state);
    ai->state_burrow = state;
    state = psz_new(20);
    if (state)
        state = EnemyMakara_MoleIdleStateCtor(state);
    ai->state_idle = state;
    state = psz_new(32);
    if (state)
        state = EnemyMakara_MoleChaseStateCtor(state);
    ai->state_chase = state;
    state = psz_new(16);
    if (state)
        state = EnemyMakara_MoleClawStateCtor(state);
    ai->state_claw = state;
    state = psz_new(20);
    if (state)
        state = EnemyMakara_MoleRockStateCtor(state);
    ai->state_rock = state;
    state = psz_new(24);
    if (state)
        state = EnemyMakara_MoleGuardStateCtor(state);
    ai->state_guard = state;
    state = psz_new(12);
    if (state)
        state = EnemyMakara_MoleFlinchStateCtor(state);
    ai->state_flinch = state;
    state = psz_new(16);
    if (state)
        state = EnemyMakara_MoleDeathStateCtor(state);
    ai->state_death = state;
    return ai;
}
