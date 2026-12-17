// FUN_overlay_28__0219958c - readable. matched: src/ov028/FUN_overlay_28__0219958c.c
/* Construct the Frunaked AI controller and allocate all eight state objects. */
#define OV_SELF_0219958C
#include "psz_ov028.h"

void *EnemyParu_FrunakedAiCtor(EnemyParuFrunakedAi *ai)
{
    void *alloc_state;
    StageStateHost_CtorA(ai);
    ai->vtable = g_EnemyParu_FrunakedAiVtable;
    ai->state_spawn = 0;
    ai->state_walk = 0;
    ai->state_idle = 0;
    ai->state_turn_wait = 0;
    ai->state_charge_attack = 0;
    ai->state_ranged_attack = 0;
    ai->state_flinch = 0;
    ai->state_death = 0;
    ai->next_action = 0;
    ai->cycle_phase = 1;
    ai->keep_target = 0;
    ai->target_handle = ENEMY_PARU_HANDLE_NONE;
    alloc_state = psz_new(12);
    if (alloc_state)
        alloc_state = EnemyParu_FrunakedSpawnStateCtor(alloc_state);
    ai->state_spawn = alloc_state;
    alloc_state = psz_new(20);
    if (alloc_state)
        alloc_state = EnemyParu_FrunakedWalkStateCtor(alloc_state);
    ai->state_walk = alloc_state;
    alloc_state = psz_new(12);
    if (alloc_state)
        alloc_state = EnemyParu_FrunakedIdleStateCtor(alloc_state);
    ai->state_idle = alloc_state;
    alloc_state = psz_new(12);
    if (alloc_state)
        alloc_state = EnemyParu_FrunakedTurnWaitStateCtor(alloc_state);
    ai->state_turn_wait = alloc_state;
    alloc_state = psz_new(28);
    if (alloc_state)
        alloc_state = EnemyParu_FrunakedChargeStateCtor(alloc_state);
    ai->state_charge_attack = alloc_state;
    alloc_state = psz_new(12);
    if (alloc_state)
        alloc_state = EnemyParu_FrunakedRangedStateCtor(alloc_state);
    ai->state_ranged_attack = alloc_state;
    alloc_state = psz_new(12);
    if (alloc_state)
        alloc_state = EnemyParu_FrunakedFlinchStateCtor(alloc_state);
    ai->state_flinch = alloc_state;
    alloc_state = psz_new(16);
    if (alloc_state)
        alloc_state = EnemyParu_FrunakedDeathStateCtor(alloc_state);
    ai->state_death = alloc_state;
    return ai;
}
