// FUN_overlay_25__021985f4 - readable. matched: src/ov025/FUN_overlay_25__021985f4.c
/* Construct the Roc AI controller and allocate its six behavior states. */
#define OV_SELF_021985F4
#include "psz_ov025.h"

void *EnemyOzette_RocAiCtor(EnemyOzetteRocAi *ai_ctrl)
{
    void *state_obj;

    StageStateHost_CtorA(ai_ctrl);
    ai_ctrl->vtable = g_EnemyOzette_RocAiVtable;
    ai_ctrl->state_spawn = 0;
    ai_ctrl->state_flinch = 0;
    ai_ctrl->state_death = 0;
    ai_ctrl->state_hover = 0;
    ai_ctrl->state_circle = 0;
    ai_ctrl->state_attack = 0;
    ai_ctrl->next_action = 1;
    ai_ctrl->target_handle = ENEMY_OZETTE_HANDLE_NONE;
    ai_ctrl->hp_trigger_mask = 0;

    state_obj = psz_new(16);
    if (state_obj)
        state_obj = EnemyOzette_RocSpawnStateCtor(state_obj);
    ai_ctrl->state_spawn = state_obj;

    state_obj = psz_new(12);
    if (state_obj)
        state_obj = EnemyOzette_RocFlinchStateCtor(state_obj);
    ai_ctrl->state_flinch = state_obj;

    state_obj = psz_new(16);
    if (state_obj)
        state_obj = EnemyOzette_RocDeathStateCtor(state_obj);
    ai_ctrl->state_death = state_obj;

    state_obj = psz_new(16);
    if (state_obj)
        state_obj = EnemyOzette_RocHoverStateCtor(state_obj);
    ai_ctrl->state_hover = state_obj;

    state_obj = psz_new(20);
    if (state_obj)
        state_obj = EnemyOzette_RocCircleStateCtor(state_obj);
    ai_ctrl->state_circle = state_obj;

    state_obj = psz_new(12);
    if (state_obj)
        state_obj = EnemyOzette_RocAttackStateCtor(state_obj);
    ai_ctrl->state_attack = state_obj;

    return ai_ctrl;
}
