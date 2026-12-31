// FUN_overlay_24__0219ad7c - readable. matched: src/ov024/FUN_overlay_24__0219ad7c.c
/* Destroy the Vulture AI controller, release its five child states, and free memory. */
#define OV_SELF_0219AD7C
#include "psz_ov024.h"

void *EnemyGurhacia_VultureAi_DeletingDtor(EnemyGurhaciaVultureAi *ai_ctrl)
{
    void *child;
    ai_ctrl->vtable = g_EnemyGurhacia_VultureAiVtable;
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
    child = ai_ctrl->state_wander;
    if (child) {
        if (child)
            OV024_VCALL4_RELEASE(child);
        ai_ctrl->state_wander = 0;
    }
    StageStateHost_DtorB(ai_ctrl);
    psz_delete(ai_ctrl);
    return ai_ctrl;
}
