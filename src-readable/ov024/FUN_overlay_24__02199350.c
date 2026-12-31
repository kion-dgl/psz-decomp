// FUN_overlay_24__02199350 - readable. matched: src/ov024/FUN_overlay_24__02199350.c
/* Destroy the Lion AI controller and release its eight child states in reverse order. */
#define OV_SELF_02199350
#include "psz_ov024.h"

void *EnemyGurhacia_LionAi_Dtor(EnemyGurhaciaLionAi *ai_ctrl)
{
    void *child;
    ai_ctrl->vtable = g_EnemyGurhacia_LionAiVtable;
    child = ai_ctrl->state_rest;
    if (child) {
        if (child)
            OV024_VCALL4_RELEASE(child);
        ai_ctrl->state_rest = 0;
    }
    child = ai_ctrl->state_roar;
    if (child) {
        if (child)
            OV024_VCALL4_RELEASE(child);
        ai_ctrl->state_roar = 0;
    }
    child = ai_ctrl->state_breath;
    if (child) {
        if (child)
            OV024_VCALL4_RELEASE(child);
        ai_ctrl->state_breath = 0;
    }
    child = ai_ctrl->state_fireball;
    if (child) {
        if (child)
            OV024_VCALL4_RELEASE(child);
        ai_ctrl->state_fireball = 0;
    }
    child = ai_ctrl->state_walk;
    if (child) {
        if (child)
            OV024_VCALL4_RELEASE(child);
        ai_ctrl->state_walk = 0;
    }
    child = ai_ctrl->state_death;
    if (child) {
        if (child)
            OV024_VCALL4_RELEASE(child);
        ai_ctrl->state_death = 0;
    }
    child = ai_ctrl->state_flinch;
    if (child) {
        if (child)
            OV024_VCALL4_RELEASE(child);
        ai_ctrl->state_flinch = 0;
    }
    child = ai_ctrl->state_idle;
    if (child) {
        if (child)
            OV024_VCALL4_RELEASE(child);
        ai_ctrl->state_idle = 0;
    }
    StageStateHost_DtorB(ai_ctrl);
    return ai_ctrl;
}
