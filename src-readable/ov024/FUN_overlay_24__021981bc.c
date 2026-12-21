// FUN_overlay_24__021981bc - readable. matched: src/ov024/FUN_overlay_24__021981bc.c
/* Destroy the Snake AI controller, release its nine child states, and free memory. */
#define OV_SELF_021981BC
#include "psz_ov024.h"

void *EnemyGurhacia_SnakeAi_DeletingDtor(EnemyGurhaciaSnakeAi *ai_ctrl)
{
    void *child;
    ai_ctrl->vtable = g_EnemyGurhacia_SnakeAiVtable;
    child = ai_ctrl->state_submerge;
    if (child) {
        if (child)
            OV024_VCALL4_RELEASE(child);
        ai_ctrl->state_submerge = 0;
    }
    child = ai_ctrl->state_emerge;
    if (child) {
        if (child)
            OV024_VCALL4_RELEASE(child);
        ai_ctrl->state_emerge = 0;
    }
    child = ai_ctrl->state_lunge;
    if (child) {
        if (child)
            OV024_VCALL4_RELEASE(child);
        ai_ctrl->state_lunge = 0;
    }
    child = ai_ctrl->state_bite;
    if (child) {
        if (child)
            OV024_VCALL4_RELEASE(child);
        ai_ctrl->state_bite = 0;
    }
    child = ai_ctrl->state_burrow;
    if (child) {
        if (child)
            OV024_VCALL4_RELEASE(child);
        ai_ctrl->state_burrow = 0;
    }
    child = ai_ctrl->state_approach;
    if (child) {
        if (child)
            OV024_VCALL4_RELEASE(child);
        ai_ctrl->state_approach = 0;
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
    psz_delete(ai_ctrl);
    return ai_ctrl;
}
