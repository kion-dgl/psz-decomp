// FUN_overlay_24__0219b6a0 - readable. matched: src/ov024/FUN_overlay_24__0219b6a0.c
/* Construct the Hyena AI controller and allocate its seven concrete behavior states. */
#define OV_SELF_0219B6A0
#include "psz_ov024.h"

void *EnemyGurhacia_HyenaAi_Ctor(EnemyGurhaciaHyenaAi *ai_ctrl)
{
    void *state_obj;
    StageStateHost_CtorA(ai_ctrl);
    ai_ctrl->vtable = g_EnemyGurhacia_HyenaAiVtable;
    ai_ctrl->state_idle = 0;
    ai_ctrl->state_approach = 0;
    ai_ctrl->state_bark = 0;
    ai_ctrl->state_strafe = 0;
    ai_ctrl->state_lunge = 0;
    ai_ctrl->state_flinch = 0;
    ai_ctrl->state_death = 0;
    ai_ctrl->target_id = ENEMY_GURHACIA_HANDLE_NONE;
    ai_ctrl->aux = 0;
    state_obj = psz_new(24u);
    if (state_obj)
        state_obj = EnemyGurhacia_HyenaIdleState_Ctor(state_obj);
    ai_ctrl->state_idle = state_obj;
    state_obj = psz_new(36u);
    if (state_obj)
        state_obj = EnemyGurhacia_HyenaApproachState_Ctor(state_obj);
    ai_ctrl->state_approach = state_obj;
    state_obj = psz_new(16u);
    if (state_obj)
        state_obj = EnemyGurhacia_HyenaStrafeState_Ctor(state_obj);
    ai_ctrl->state_strafe = state_obj;
    state_obj = psz_new(20u);
    if (state_obj)
        state_obj = EnemyGurhacia_HyenaBarkState_Ctor(state_obj);
    ai_ctrl->state_bark = state_obj;
    state_obj = psz_new(36u);
    if (state_obj)
        state_obj = EnemyGurhacia_HyenaLungeState_Ctor(state_obj);
    ai_ctrl->state_lunge = state_obj;
    state_obj = psz_new(12u);
    if (state_obj)
        state_obj = EnemyGurhacia_HyenaFlinchState_Ctor(state_obj);
    ai_ctrl->state_flinch = state_obj;
    state_obj = psz_new(16u);
    if (state_obj)
        state_obj = EnemyGurhacia_HyenaDeathState_Ctor(state_obj);
    ai_ctrl->state_death = state_obj;
    return ai_ctrl;
}
