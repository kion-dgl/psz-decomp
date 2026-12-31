// FUN_overlay_24__0219ac30 - readable. matched: src/ov024/FUN_overlay_24__0219ac30.c
/* Construct the Vulture AI controller and allocate its five concrete behavior states. */
#define OV_SELF_0219AC30
#include "psz_ov024.h"

void *EnemyGurhacia_VultureAi_Ctor(EnemyGurhaciaVultureAi *ai_ctrl)
{
    void *state_obj;
    StageStateHost_CtorA(ai_ctrl);
    ai_ctrl->vtable = g_EnemyGurhacia_VultureAiVtable;
    ai_ctrl->state_idle = 0;
    ai_ctrl->state_attack = 0;
    ai_ctrl->state_death = 0;
    ai_ctrl->state_flinch = 0;
    ai_ctrl->state_wander = 0;
    ai_ctrl->target_id = ENEMY_GURHACIA_HANDLE_NONE;
    ai_ctrl->did_swoop = 0;
    state_obj = psz_new(12u);
    if (state_obj)
        state_obj = EnemyGurhacia_VultureIdleState_Ctor(state_obj);
    ai_ctrl->state_idle = state_obj;
    state_obj = psz_new(36u);
    if (state_obj)
        state_obj = EnemyGurhacia_VultureAttackState_Ctor(state_obj);
    ai_ctrl->state_attack = state_obj;
    state_obj = psz_new(12u);
    if (state_obj)
        state_obj = EnemyGurhacia_VultureFlinchState_Ctor(state_obj);
    ai_ctrl->state_flinch = state_obj;
    state_obj = psz_new(28u);
    if (state_obj)
        state_obj = EnemyGurhacia_VultureRetreatState_Ctor(state_obj);
    ai_ctrl->state_death = state_obj;
    state_obj = psz_new(48u);
    if (state_obj)
        state_obj = EnemyGurhacia_VultureWanderState_Ctor(state_obj);
    ai_ctrl->state_wander = state_obj;
    return ai_ctrl;
}
