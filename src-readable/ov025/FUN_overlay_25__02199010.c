// FUN_overlay_25__02199010 - readable. matched: src/ov025/FUN_overlay_25__02199010.c
/* Non-deleting destructor for the Seal AI controller releasing its seven owned states. */
#define OV_SELF_02199010
#include "psz_ov025.h"

void *EnemyOzette_SealAiDtor(EnemyOzetteSealAi *ai_ctrl)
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
    return ai_ctrl;
}
