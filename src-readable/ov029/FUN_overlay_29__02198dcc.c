// FUN_overlay_29__02198dcc - readable. matched: src/ov029/FUN_overlay_29__02198dcc.c
/* Construct the Finjer AI controller and allocate its seven AI state objects. */
#define OV_SELF_02198DCC
#include "psz_ov029.h"

void *EnemyArca_FinjerAiCtor(EnemyArcaFinjerAi *ai)
{
    void *state_obj;
    StageStateHost_CtorA(ai);
    ai->vtable = OV029_PTR_VPTR(g_EnemyArca_FinjerAiVt);
    ai->state_spawn = 0;
    ai->state_flinch = 0;
    ai->state_death = 0;
    ai->state_idle = 0;
    ai->state_charge = 0;
    ai->state_attack = 0;
    ai->state_orbit = 0;
    ai->next_action = 0;
    ai->target_id = ENEMY_ARCA_HANDLE_NONE;
    state_obj = psz_new(12u);
    if (state_obj)
        state_obj = EnemyArca_FinjerSpawnStateCtor(state_obj);
    ai->state_spawn = state_obj;
    state_obj = psz_new(12u);
    if (state_obj)
        state_obj = EnemyArca_FinjerFlinchStateCtor(state_obj);
    ai->state_flinch = state_obj;
    state_obj = psz_new(16u);
    if (state_obj)
        state_obj = EnemyArca_FinjerDeathStateCtor(state_obj);
    ai->state_death = state_obj;
    state_obj = psz_new(20u);
    if (state_obj)
        state_obj = EnemyArca_FinjerIdleStateCtor(state_obj);
    ai->state_idle = state_obj;
    state_obj = psz_new(16u);
    if (state_obj)
        state_obj = EnemyArca_FinjerChargeStateCtor(state_obj);
    ai->state_charge = state_obj;
    state_obj = psz_new(12u);
    if (state_obj)
        state_obj = EnemyArca_FinjerAttackStateCtor(state_obj);
    ai->state_attack = state_obj;
    state_obj = psz_new(16u);
    if (state_obj)
        state_obj = EnemyArca_FinjerOrbitStateCtor(state_obj);
    ai->state_orbit = state_obj;
    return ai;
}
