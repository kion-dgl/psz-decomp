// FUN_overlay_24__0219a440 - readable. matched: src/ov024/FUN_overlay_24__0219a440.c
/* Construct the Lizard AI controller and allocate its six concrete behavior states. */
#define OV_SELF_0219A440
#include "psz_ov024.h"

void *EnemyGurhacia_LizardAi_Ctor(EnemyGurhaciaLizardAi *ai_ctrl)
{
    void *state_obj;
    StageStateHost_CtorA(ai_ctrl);
    ai_ctrl->vtable = g_EnemyGurhacia_LizardAiVtable;
    ai_ctrl->state_idle = 0;
    ai_ctrl->state_attack = 0;
    ai_ctrl->state_flinch = 0;
    ai_ctrl->state_death = 0;
    ai_ctrl->state_taunt = 0;
    ai_ctrl->state_move = 0;
    ai_ctrl->target_id = ENEMY_GURHACIA_HANDLE_NONE;
    ai_ctrl->attack_kind = 0;
    state_obj = psz_new(12u);
    if (state_obj)
        state_obj = EnemyGurhacia_LizardIdleState_Ctor(state_obj);
    ai_ctrl->state_idle = state_obj;
    state_obj = psz_new(24u);
    if (state_obj)
        state_obj = EnemyGurhacia_LizardAttackState_Ctor(state_obj);
    ai_ctrl->state_attack = state_obj;
    state_obj = psz_new(12u);
    if (state_obj)
        state_obj = EnemyGurhacia_LizardFlinchState_Ctor(state_obj);
    ai_ctrl->state_flinch = state_obj;
    state_obj = psz_new(16u);
    if (state_obj)
        state_obj = EnemyGurhacia_LizardDeathState_Ctor(state_obj);
    ai_ctrl->state_death = state_obj;
    state_obj = psz_new(12u);
    if (state_obj)
        state_obj = EnemyGurhacia_LizardTauntState_Ctor(state_obj);
    ai_ctrl->state_taunt = state_obj;
    state_obj = psz_new(20u);
    if (state_obj)
        state_obj = EnemyGurhacia_LizardMoveState_Ctor(state_obj);
    ai_ctrl->state_move = state_obj;
    return ai_ctrl;
}
