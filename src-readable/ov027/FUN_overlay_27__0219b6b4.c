// FUN_overlay_27__0219b6b4 - readable. matched: src/ov027/FUN_overlay_27__0219b6b4.c
/* Construct the Tiger AI controller and allocate all seven child states. */
#define OV_SELF_0219B6B4
#include "psz_ov027.h"

void *EnemyMakara_TigerAiCtor(EnemyMakaraTigerAi *ai)
{
    void *state;
    StageStateHost_CtorA(ai);
    ai->vtable = g_EnemyMakara_TigerAiVtable;
    ai->state_spawn = 0;
    ai->state_prowl = 0;
    ai->state_idle = 0;
    ai->state_strafe = 0;
    ai->state_lunge = 0;
    ai->state_flinch = 0;
    ai->state_death = 0;
    ai->target_handle = ENEMY_MAKARA_HANDLE_NONE;
    ai->pad_50 = 0;
    state = psz_new(24);
    if (state)
        state = EnemyMakara_TigerSpawnStateCtor(state);
    ai->state_spawn = state;
    state = psz_new(36);
    if (state)
        state = EnemyMakara_TigerProwlStateCtor(state);
    ai->state_prowl = state;
    state = psz_new(16);
    if (state)
        state = EnemyMakara_TigerStrafeStateCtor(state);
    ai->state_strafe = state;
    state = psz_new(20);
    if (state)
        state = EnemyMakara_TigerIdleStateCtor(state);
    ai->state_idle = state;
    state = psz_new(36);
    if (state)
        state = EnemyMakara_TigerLungeStateCtor(state);
    ai->state_lunge = state;
    state = psz_new(12);
    if (state)
        state = EnemyMakara_TigerFlinchStateCtor(state);
    ai->state_flinch = state;
    state = psz_new(16);
    if (state)
        state = EnemyMakara_TigerDeathStateCtor(state);
    ai->state_death = state;
    return ai;
}
