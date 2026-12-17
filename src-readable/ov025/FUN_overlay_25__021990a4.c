// FUN_overlay_25__021990a4 - readable. matched: src/ov025/FUN_overlay_25__021990a4.c
/* Deleting destructor for the Seal AI controller releasing its seven owned states. */
#define OV_SELF_021990A4
#include "psz_ov025.h"

void *EnemyOzette_SealAiDeletingDtor(EnemyOzetteSealAi *ai_ctrl)
{
    void *child;

    ai_ctrl->vtable = g_EnemyOzette_SealAiVtable;
    child = ai_ctrl->state_spawn;
    if (child) {
        if (child)
            OV025_VCALL4_RELEASE(child);
        ai_ctrl->state_spawn = 0;
    }
    child = ai_ctrl->state_idle;
    if (child) {
        if (child)
            OV025_VCALL4_RELEASE(child);
        ai_ctrl->state_idle = 0;
    }
    child = ai_ctrl->state_chase;
    if (child) {
        if (child)
            OV025_VCALL4_RELEASE(child);
        ai_ctrl->state_chase = 0;
    }
    child = ai_ctrl->state_spin_dash;
    if (child) {
        if (child)
            OV025_VCALL4_RELEASE(child);
        ai_ctrl->state_spin_dash = 0;
    }
    child = ai_ctrl->state_breath;
    if (child) {
        if (child)
            OV025_VCALL4_RELEASE(child);
        ai_ctrl->state_breath = 0;
    }
    child = ai_ctrl->state_flinch;
    if (child) {
        if (child)
            OV025_VCALL4_RELEASE(child);
        ai_ctrl->state_flinch = 0;
    }
    child = ai_ctrl->state_death;
    if (child) {
        if (child)
            OV025_VCALL4_RELEASE(child);
        ai_ctrl->state_death = 0;
    }
    StageStateHost_DtorB(ai_ctrl);
    psz_delete(ai_ctrl);
    return ai_ctrl;
}
