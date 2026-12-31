// FUN_overlay_25__0219a028 - readable. matched: src/ov025/FUN_overlay_25__0219a028.c
/* Construct the Frog AI controller and allocate its eight behavior states. */
#define OV_SELF_0219A028
#include "psz_ov025.h"

void *EnemyOzette_FrogAiCtor(EnemyOzetteFrogAi *ai_ctrl)
{
    void *state_obj;

    StageStateHost_CtorA(ai_ctrl);
    ai_ctrl->vtable = g_EnemyOzette_FrogAiVtable;
    ai_ctrl->state_spawn = 0;
    ai_ctrl->state_decide = 0;
    ai_ctrl->state_flinch = 0;
    ai_ctrl->state_death = 0;
    ai_ctrl->state_spit = 0;
    ai_ctrl->state_tongue = 0;
    ai_ctrl->state_hop = 0;
    ai_ctrl->state_turn = 0;
    ai_ctrl->next_action = 0;
    ai_ctrl->target_handle = ENEMY_OZETTE_HANDLE_NONE;
    ai_ctrl->move_count = 0;

    state_obj = psz_new(12);
    if (state_obj)
        state_obj = EnemyOzette_FrogSpawnStateCtor(state_obj);
    ai_ctrl->state_spawn = state_obj;

    state_obj = psz_new(20);
    if (state_obj)
        state_obj = EnemyOzette_FrogDecideStateCtor(state_obj);
    ai_ctrl->state_decide = state_obj;

    state_obj = psz_new(12);
    if (state_obj)
        state_obj = EnemyOzette_FrogFlinchStateCtor(state_obj);
    ai_ctrl->state_flinch = state_obj;

    state_obj = psz_new(16);
    if (state_obj)
        state_obj = EnemyOzette_FrogDeathStateCtor(state_obj);
    ai_ctrl->state_death = state_obj;

    state_obj = psz_new(24);
    if (state_obj)
        state_obj = EnemyOzette_FrogSpitStateCtor(state_obj);
    ai_ctrl->state_spit = state_obj;

    state_obj = psz_new(24);
    if (state_obj)
        state_obj = EnemyOzette_FrogTongueStateCtor(state_obj);
    ai_ctrl->state_tongue = state_obj;

    state_obj = psz_new(24);
    if (state_obj)
        state_obj = EnemyOzette_FrogHopStateCtor(state_obj);
    ai_ctrl->state_hop = state_obj;

    state_obj = psz_new(28);
    if (state_obj)
        state_obj = EnemyOzette_FrogTurnStateCtor(state_obj);
    ai_ctrl->state_turn = state_obj;

    return ai_ctrl;
}
