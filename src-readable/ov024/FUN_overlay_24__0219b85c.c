// FUN_overlay_24__0219b85c - readable. matched: src/ov024/FUN_overlay_24__0219b85c.c
/* Destroy the Hyena AI controller, release its seven child states, and free memory. */
#define OV_SELF_0219B85C
#include "psz_ov024.h"

void *EnemyGurhacia_HyenaAi_DeletingDtor(EnemyGurhaciaHyenaAi *ai_ctrl)
{
    void *child;
    ai_ctrl->vtable = g_EnemyGurhacia_HyenaAiVtable;
    child = ai_ctrl->state_idle;
    if (child) {
        if (child)
            OV024_VCALL4_RELEASE(child);
        ai_ctrl->state_idle = 0;
    }
    child = ai_ctrl->state_approach;
    if (child) {
        if (child)
            OV024_VCALL4_RELEASE(child);
        ai_ctrl->state_approach = 0;
    }
    child = ai_ctrl->state_strafe;
    if (child) {
        if (child)
            OV024_VCALL4_RELEASE(child);
        ai_ctrl->state_strafe = 0;
    }
    child = ai_ctrl->state_bark;
    if (child) {
        if (child)
            OV024_VCALL4_RELEASE(child);
        ai_ctrl->state_bark = 0;
    }
    child = ai_ctrl->state_lunge;
    if (child) {
        if (child)
            OV024_VCALL4_RELEASE(child);
        ai_ctrl->state_lunge = 0;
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
    StageStateHost_DtorB(ai_ctrl);
    psz_delete(ai_ctrl);
    return ai_ctrl;
}
