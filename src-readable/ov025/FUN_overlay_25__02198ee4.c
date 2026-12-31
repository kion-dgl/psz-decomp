// FUN_overlay_25__02198ee4 - readable. matched: src/ov025/FUN_overlay_25__02198ee4.c
/* Construct the Seal AI controller and allocate its seven behavior states. */
#define OV_SELF_02198EE4
#include "psz_ov025.h"

void *EnemyOzette_SealAiCtor(EnemyOzetteSealAi *ai_ctrl)
{
    void *state_obj;

    StageStateHost_CtorA(ai_ctrl);
    ai_ctrl->vtable = g_EnemyOzette_SealAiVtable;
    ai_ctrl->state_spawn = 0;
    ai_ctrl->state_idle = 0;
    ai_ctrl->state_chase = 0;
    ai_ctrl->state_spin_dash = 0;
    ai_ctrl->state_breath = 0;
    ai_ctrl->state_flinch = 0;
    ai_ctrl->state_death = 0;
    ai_ctrl->pending_action = 0;
    ai_ctrl->phase = 0;
    ai_ctrl->target_handle = ENEMY_OZETTE_HANDLE_NONE;
    ai_ctrl->hit_count = 0;

    state_obj = psz_new(12);
    if (state_obj)
        state_obj = EnemyOzette_SealSpawnStateCtor(state_obj);
    ai_ctrl->state_spawn = state_obj;

    state_obj = psz_new(20);
    if (state_obj)
        state_obj = EnemyOzette_SealIdleStateCtor(state_obj);
    ai_ctrl->state_idle = state_obj;

    state_obj = psz_new(16);
    if (state_obj)
        state_obj = EnemyOzette_SealChaseStateCtor(state_obj);
    ai_ctrl->state_chase = state_obj;

    state_obj = psz_new(20);
    if (state_obj)
        state_obj = EnemyOzette_SealSpinDashStateCtor(state_obj);
    ai_ctrl->state_spin_dash = state_obj;

    state_obj = psz_new(20);
    if (state_obj)
        state_obj = EnemyOzette_SealBreathStateCtor(state_obj);
    ai_ctrl->state_breath = state_obj;

    state_obj = psz_new(12);
    if (state_obj)
        state_obj = EnemyOzette_SealFlinchStateCtor(state_obj);
    ai_ctrl->state_flinch = state_obj;

    state_obj = psz_new(16);
    if (state_obj)
        state_obj = EnemyOzette_SealDeathStateCtor(state_obj);
    ai_ctrl->state_death = state_obj;

    return ai_ctrl;
}
