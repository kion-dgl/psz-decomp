// FUN_overlay_24__021991f0 - readable. matched: src/ov024/FUN_overlay_24__021991f0.c
/* Construct the Lion AI controller and allocate its eight concrete behavior states. */
#define OV_SELF_021991F0
#include "psz_ov024.h"

void *EnemyGurhacia_LionAi_Ctor(EnemyGurhaciaLionAi *ai_ctrl)
{
    void *state_obj;
    StageStateHost_CtorA(ai_ctrl);
    ai_ctrl->vtable = g_EnemyGurhacia_LionAiVtable;
    ai_ctrl->cooldown_frames = 0;
    ai_ctrl->retarget_timer = g_EnemyGurhacia_ZeroFx;
    ai_ctrl->target_id = ENEMY_GURHACIA_HANDLE_NONE;
    ai_ctrl->prev_status = ENEMY_GURHACIA_HANDLE_NONE;
    ai_ctrl->rear_hit_count = 0;
    ai_ctrl->damage_accum = 0;
    ai_ctrl->sync_pending = 0;
    ai_ctrl->forced_action = ENEMY_GURHACIA_HANDLE_NONE;
    ai_ctrl->state_idle = 0;
    ai_ctrl->state_flinch = 0;
    ai_ctrl->state_death = 0;
    ai_ctrl->state_walk = 0;
    ai_ctrl->state_fireball = 0;
    ai_ctrl->state_breath = 0;
    ai_ctrl->state_roar = 0;
    ai_ctrl->state_rest = 0;
    state_obj = psz_new(28u);
    if (state_obj)
        state_obj = EnemyGurhacia_LionIdleState_Ctor(state_obj);
    ai_ctrl->state_idle = state_obj;
    state_obj = psz_new(12u);
    if (state_obj)
        state_obj = EnemyGurhacia_LionFlinchState_Ctor(state_obj);
    ai_ctrl->state_flinch = state_obj;
    state_obj = psz_new(16u);
    if (state_obj)
        state_obj = EnemyGurhacia_LionDeathState_Ctor(state_obj);
    ai_ctrl->state_death = state_obj;
    state_obj = psz_new(12u);
    if (state_obj)
        state_obj = EnemyGurhacia_LionWalkState_Ctor(state_obj);
    ai_ctrl->state_walk = state_obj;
    state_obj = psz_new(20u);
    if (state_obj)
        state_obj = EnemyGurhacia_LionFireballState_Ctor(state_obj);
    ai_ctrl->state_fireball = state_obj;
    state_obj = psz_new(12u);
    if (state_obj)
        state_obj = EnemyGurhacia_LionBreathState_Ctor(state_obj);
    ai_ctrl->state_breath = state_obj;
    state_obj = psz_new(20u);
    if (state_obj)
        state_obj = EnemyGurhacia_LionRoarState_Ctor(state_obj);
    ai_ctrl->state_roar = state_obj;
    state_obj = psz_new(12u);
    if (state_obj)
        state_obj = EnemyGurhacia_LionRestState_Ctor(state_obj);
    ai_ctrl->state_rest = state_obj;
    return ai_ctrl;
}
