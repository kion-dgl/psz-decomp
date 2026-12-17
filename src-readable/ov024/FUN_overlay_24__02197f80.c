// FUN_overlay_24__02197f80 - readable. matched: src/ov024/FUN_overlay_24__02197f80.c
/* Construct the Snake AI controller and allocate its nine concrete behavior states. */
#define OV_SELF_02197F80
#include "psz_ov024.h"

void *EnemyGurhacia_SnakeAi_Ctor(EnemyGurhaciaSnakeAi *ai_ctrl)
{
    void *state_obj;
    StageStateHost_CtorA(ai_ctrl);
    ai_ctrl->vtable = g_EnemyGurhacia_SnakeAiVtable;
    ai_ctrl->state_idle = 0;
    ai_ctrl->state_flinch = 0;
    ai_ctrl->state_death = 0;
    ai_ctrl->state_approach = 0;
    ai_ctrl->state_burrow = 0;
    ai_ctrl->state_bite = 0;
    ai_ctrl->state_lunge = 0;
    ai_ctrl->state_emerge = 0;
    ai_ctrl->state_submerge = 0;
    ai_ctrl->next_action = 0;
    ai_ctrl->target_id = ENEMY_GURHACIA_HANDLE_NONE;
    state_obj = psz_new(16u);
    if (state_obj)
        state_obj = EnemyGurhacia_SnakeIdleState_Ctor(state_obj);
    ai_ctrl->state_idle = state_obj;
    state_obj = psz_new(12u);
    if (state_obj)
        state_obj = EnemyGurhacia_SnakeFlinchState_Ctor(state_obj);
    ai_ctrl->state_flinch = state_obj;
    state_obj = psz_new(16u);
    if (state_obj)
        state_obj = EnemyGurhacia_SnakeDeathState_Ctor(state_obj);
    ai_ctrl->state_death = state_obj;
    state_obj = psz_new(12u);
    if (state_obj)
        state_obj = EnemyGurhacia_SnakeApproachState_Ctor(state_obj);
    ai_ctrl->state_approach = state_obj;
    state_obj = psz_new(16u);
    if (state_obj)
        state_obj = EnemyGurhacia_SnakeBurrowState_Ctor(state_obj);
    ai_ctrl->state_burrow = state_obj;
    state_obj = psz_new(16u);
    if (state_obj)
        state_obj = EnemyGurhacia_SnakeBiteState_Ctor(state_obj);
    ai_ctrl->state_bite = state_obj;
    state_obj = psz_new(16u);
    if (state_obj)
        state_obj = EnemyGurhacia_SnakeLungeState_Ctor(state_obj);
    ai_ctrl->state_lunge = state_obj;
    state_obj = psz_new(12u);
    if (state_obj)
        state_obj = EnemyGurhacia_SnakeEmergeState_Ctor(state_obj);
    ai_ctrl->state_emerge = state_obj;
    state_obj = psz_new(12u);
    if (state_obj)
        state_obj = EnemyGurhacia_SnakeSubmergeState_Ctor(state_obj);
    ai_ctrl->state_submerge = state_obj;
    return ai_ctrl;
}
