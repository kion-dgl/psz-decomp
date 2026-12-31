// FUN_overlay_25__0219878c - readable. matched: src/ov025/FUN_overlay_25__0219878c.c
/* Deleting destructor for the Roc AI controller releasing its six owned states in reverse order. */
#define OV_SELF_0219878C
#include "psz_ov025.h"

void *EnemyOzette_RocAiDeletingDtor(EnemyOzetteRocAi *ai_ctrl)
{
    void *child;

    ai_ctrl->vtable = g_EnemyOzette_RocAiVtable;
    child = ai_ctrl->state_attack;
    if (child) {
        if (child)
            OV025_VCALL4_RELEASE(child);
        ai_ctrl->state_attack = 0;
    }
    child = ai_ctrl->state_circle;
    if (child) {
        if (child)
            OV025_VCALL4_RELEASE(child);
        ai_ctrl->state_circle = 0;
    }
    child = ai_ctrl->state_hover;
    if (child) {
        if (child)
            OV025_VCALL4_RELEASE(child);
        ai_ctrl->state_hover = 0;
    }
    child = ai_ctrl->state_death;
    if (child) {
        if (child)
            OV025_VCALL4_RELEASE(child);
        ai_ctrl->state_death = 0;
    }
    child = ai_ctrl->state_flinch;
    if (child) {
        if (child)
            OV025_VCALL4_RELEASE(child);
        ai_ctrl->state_flinch = 0;
    }
    child = ai_ctrl->state_spawn;
    if (child) {
        if (child)
            OV025_VCALL4_RELEASE(child);
        ai_ctrl->state_spawn = 0;
    }
    StageStateHost_DtorB(ai_ctrl);
    psz_delete(ai_ctrl);
    return ai_ctrl;
}
