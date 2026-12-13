// FUN_overlay_24__0219a5d0 - readable. matched: src/ov024/FUN_overlay_24__0219a5d0.c
/* Destroy the Lizard AI controller, release its six child states, clear shared aggro, and free. */
#define OV_SELF_0219A5D0
#include "psz_ov024.h"

void *EnemyGurhacia_LizardAi_DeletingDtor(EnemyGurhaciaLizardAi *ai_ctrl)
{
    void *child;
    ai_ctrl->vtable = g_EnemyGurhacia_LizardAiVtable;
    child = ai_ctrl->state_idle;
    if (child) {
        if (child)
            OV024_VCALL4_RELEASE(child);
        ai_ctrl->state_idle = 0;
    }
    child = ai_ctrl->state_attack;
    if (child) {
        if (child)
            OV024_VCALL4_RELEASE(child);
        ai_ctrl->state_attack = 0;
    }
    child = ai_ctrl->state_flinch;
    if (child) {
        if (child)
            OV024_VCALL4_RELEASE(child);
        ai_ctrl->state_flinch = 0;
    }
    child = ai_ctrl->state_death;
    if (child) {
        if (child)
            OV024_VCALL4_RELEASE(child);
        ai_ctrl->state_death = 0;
    }
    child = ai_ctrl->state_taunt;
    if (child) {
        if (child)
            OV024_VCALL4_RELEASE(child);
        ai_ctrl->state_taunt = 0;
    }
    child = ai_ctrl->state_move;
    if (child) {
        if (child)
            OV024_VCALL4_RELEASE(child);
        ai_ctrl->state_move = 0;
    }
    g_EnemyGurhacia_LizardParams[1] = ENEMY_GURHACIA_HANDLE_NONE;
    StageStateHost_DtorB(ai_ctrl);
    psz_delete(ai_ctrl);
    return ai_ctrl;
}
