// FUN_overlay_26__02199a18 - readable. matched: src/ov026/FUN_overlay_26__02199a18.c
/* Destruct and free the Hildegigas AI controller and all eight owned states. */
#define OV_SELF_02199A18
#include "psz_ov026.h"

void *EnemyRioh_HildegigasAiDeletingDtor(EnemyRiohHildegigasAi *ai_ctrl)
{
    void *child;
    ai_ctrl->vtable = g_EnemyRioh_HildegigasAiVtable;
    child = ai_ctrl->state_spawn;
    if (child) {
        if (child)
            OV026_VCALL4_RELEASE(child);
        ai_ctrl->state_spawn = 0;
    }
    child = ai_ctrl->state_punch;
    if (child) {
        if (child)
            OV026_VCALL4_RELEASE(child);
        ai_ctrl->state_punch = 0;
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
    child = ai_ctrl->state_leap;
    if (child) {
        if (child)
            OV026_VCALL4_RELEASE(child);
        ai_ctrl->state_leap = 0;
    }
    child = ai_ctrl->state_rush;
    if (child) {
        if (child)
            OV026_VCALL4_RELEASE(child);
        ai_ctrl->state_rush = 0;
    }
    child = ai_ctrl->state_idle;
    if (child) {
        if (child)
            OV026_VCALL4_RELEASE(child);
        ai_ctrl->state_idle = 0;
    }
    child = ai_ctrl->state_chase;
    if (child) {
        if (child)
            OV026_VCALL4_RELEASE(child);
        ai_ctrl->state_chase = 0;
    }
    StageStateHost_DtorB(ai_ctrl);
    psz_delete(ai_ctrl);
    return ai_ctrl;
}
