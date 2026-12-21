// FUN_overlay_26__02198f24 - readable. matched: src/ov026/FUN_overlay_26__02198f24.c
/* Destruct the Reyhound AI controller and release all seven owned states. */
#define OV_SELF_02198F24
#include "psz_ov026.h"

void *EnemyRioh_ReyhoundAiDtor(EnemyRiohReyhoundAi *ai_ctrl)
{
    void *child;
    ai_ctrl->vtable = g_EnemyRioh_ReyhoundAiVtable;
    child = ai_ctrl->state_spawn;
    if (child) {
        if (child)
            OV026_VCALL4_RELEASE(child);
        ai_ctrl->state_spawn = 0;
    }
    child = ai_ctrl->state_strafe;
    if (child) {
        if (child)
            OV026_VCALL4_RELEASE(child);
        ai_ctrl->state_strafe = 0;
    }
    child = ai_ctrl->state_circle;
    if (child) {
        if (child)
            OV026_VCALL4_RELEASE(child);
        ai_ctrl->state_circle = 0;
    }
    child = ai_ctrl->state_wait;
    if (child) {
        if (child)
            OV026_VCALL4_RELEASE(child);
        ai_ctrl->state_wait = 0;
    }
    child = ai_ctrl->state_lunge;
    if (child) {
        if (child)
            OV026_VCALL4_RELEASE(child);
        ai_ctrl->state_lunge = 0;
    }
    child = ai_ctrl->state_flinch;
    if (child) {
        if (child)
            OV026_VCALL4_RELEASE(child);
        ai_ctrl->state_flinch = 0;
    }
    child = ai_ctrl->state_death;
    if (child) {
        if (child)
            OV026_VCALL4_RELEASE(child);
        ai_ctrl->state_death = 0;
    }
    StageStateHost_DtorB(ai_ctrl);
    return ai_ctrl;
}
