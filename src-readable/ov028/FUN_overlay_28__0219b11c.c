// FUN_overlay_28__0219b11c - readable. matched: src/ov028/FUN_overlay_28__0219b11c.c
/* Construct the Izmaela AI controller and allocate all eight state objects. */
#define OV_SELF_0219B11C
#include "psz_ov028.h"

void *EnemyParu_IzmaelaAiCtor(EnemyParuIzmaelaAi *ai)
{
    void *alloc_state;
    StageStateHost_CtorA(ai);
    ai->vtable = g_EnemyParu_IzmaelaAiVtable;
    ai->state_spawn = 0;
    ai->state_approach = 0;
    ai->state_flinch = 0;
    ai->state_death = 0;
    ai->state_backstep_orb = 0;
    ai->state_ranged_shot = 0;
    ai->state_strafe = 0;
    ai->state_idle = 0;
    ai->target_handle = ENEMY_PARU_HANDLE_NONE;
    ai->shot_quota = 0;
    ai->strafe_dir = 0;
    ai->orb_armed = 0;
    alloc_state = psz_new(12);
    if (alloc_state)
        alloc_state = EnemyParu_IzmaelaSpawnStateCtor(alloc_state);
    ai->state_spawn = alloc_state;
    alloc_state = psz_new(40);
    if (alloc_state)
        alloc_state = EnemyParu_IzmaelaApproachStateCtor(alloc_state);
    ai->state_approach = alloc_state;
    alloc_state = psz_new(12);
    if (alloc_state)
        alloc_state = EnemyParu_IzmaelaFlinchStateCtor(alloc_state);
    ai->state_flinch = alloc_state;
    alloc_state = psz_new(12);
    if (alloc_state)
        alloc_state = EnemyParu_IzmaelaDeathStateCtor(alloc_state);
    ai->state_death = alloc_state;
    alloc_state = psz_new(40);
    if (alloc_state)
        alloc_state = EnemyParu_IzmaelaBackstepStateCtor(alloc_state);
    ai->state_backstep_orb = alloc_state;
    alloc_state = psz_new(12);
    if (alloc_state)
        alloc_state = EnemyParu_IzmaelaShotStateCtor(alloc_state);
    ai->state_ranged_shot = alloc_state;
    alloc_state = psz_new(20);
    if (alloc_state)
        alloc_state = EnemyParu_IzmaelaStrafeStateCtor(alloc_state);
    ai->state_strafe = alloc_state;
    alloc_state = psz_new(12);
    if (alloc_state)
        alloc_state = EnemyParu_IzmaelaIdleStateCtor(alloc_state);
    ai->state_idle = alloc_state;
    return ai;
}
