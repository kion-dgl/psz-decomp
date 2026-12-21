// FUN_overlay_28__02198830 - readable. matched: src/ov028/FUN_overlay_28__02198830.c
/* Construct the Pobomma AI controller and allocate all eight state objects. */
#define OV_SELF_02198830
#include "psz_ov028.h"

void *EnemyParu_PobommaAiCtor(EnemyParuPobommaAi *ai)
{
    void *alloc_state;
    StageStateHost_CtorA(ai);
    ai->vtable = g_EnemyParu_PobommaAiVtable;
    ai->state_spawn = 0;
    ai->state_idle = 0;
    ai->state_flinch = 0;
    ai->state_death = 0;
    ai->state_bomb_throw = 0;
    ai->state_melee = 0;
    ai->state_hop_forward = 0;
    ai->state_turn_hop = 0;
    ai->next_action = 0;
    ai->target_handle = ENEMY_PARU_HANDLE_NONE;
    ai->hop_counter = 0;
    alloc_state = psz_new(12);
    if (alloc_state)
        alloc_state = EnemyParu_PobommaSpawnStateCtor(alloc_state);
    ai->state_spawn = alloc_state;
    alloc_state = psz_new(20);
    if (alloc_state)
        alloc_state = EnemyParu_PobommaIdleStateCtor(alloc_state);
    ai->state_idle = alloc_state;
    alloc_state = psz_new(12);
    if (alloc_state)
        alloc_state = EnemyParu_PobommaFlinchStateCtor(alloc_state);
    ai->state_flinch = alloc_state;
    alloc_state = psz_new(16);
    if (alloc_state)
        alloc_state = EnemyParu_PobommaDeathStateCtor(alloc_state);
    ai->state_death = alloc_state;
    alloc_state = psz_new(24);
    if (alloc_state)
        alloc_state = EnemyParu_PobommaBombThrowStateCtor(alloc_state);
    ai->state_bomb_throw = alloc_state;
    alloc_state = psz_new(24);
    if (alloc_state)
        alloc_state = EnemyParu_PobommaMeleeStateCtor(alloc_state);
    ai->state_melee = alloc_state;
    alloc_state = psz_new(24);
    if (alloc_state)
        alloc_state = EnemyParu_PobommaHopFwdStateCtor(alloc_state);
    ai->state_hop_forward = alloc_state;
    alloc_state = psz_new(28);
    if (alloc_state)
        alloc_state = EnemyParu_PobommaTurnHopStateCtor(alloc_state);
    ai->state_turn_hop = alloc_state;
    return ai;
}
