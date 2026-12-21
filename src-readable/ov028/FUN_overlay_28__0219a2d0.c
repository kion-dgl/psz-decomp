// FUN_overlay_28__0219a2d0 - readable. matched: src/ov028/FUN_overlay_28__0219a2d0.c
/* Construct the Bolix AI controller and allocate all six state objects. */
#define OV_SELF_0219A2D0
#include "psz_ov028.h"

void *EnemyParu_BolixAiCtor(EnemyParuBolixAi *ai)
{
    void *alloc_state;
    StageStateHost_CtorA(ai);
    ai->vtable = g_EnemyParu_BolixAiVtable;
    ai->state_uncurl = 0;
    ai->state_melee = 0;
    ai->state_flinch = 0;
    ai->state_death = 0;
    ai->state_idle = 0;
    ai->state_charge = 0;
    ai->target_handle = ENEMY_PARU_HANDLE_NONE;
    ai->just_attacked = 0;
    alloc_state = psz_new(16);
    if (alloc_state)
        alloc_state = EnemyParu_BolixUncurlStateCtor(alloc_state);
    ai->state_uncurl = alloc_state;
    alloc_state = psz_new(24);
    if (alloc_state)
        alloc_state = EnemyParu_BolixMeleeStateCtor(alloc_state);
    ai->state_melee = alloc_state;
    alloc_state = psz_new(12);
    if (alloc_state)
        alloc_state = EnemyParu_BolixFlinchStateCtor(alloc_state);
    ai->state_flinch = alloc_state;
    alloc_state = psz_new(16);
    if (alloc_state)
        alloc_state = EnemyParu_BolixDeathStateCtor(alloc_state);
    ai->state_death = alloc_state;
    alloc_state = psz_new(28);
    if (alloc_state)
        alloc_state = EnemyParu_BolixIdleStateCtor(alloc_state);
    ai->state_idle = alloc_state;
    alloc_state = psz_new(28);
    if (alloc_state)
        alloc_state = EnemyParu_BolixChargeStateCtor(alloc_state);
    ai->state_charge = alloc_state;
    return ai;
}
