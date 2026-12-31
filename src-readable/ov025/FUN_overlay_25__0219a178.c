// FUN_overlay_25__0219a178 - readable. matched: src/ov025/FUN_overlay_25__0219a178.c
/* Non-deleting destructor for the Frog AI controller releasing its eight owned states. */
#define OV_SELF_0219A178
#include "psz_ov025.h"

void *EnemyOzette_FrogAiDtor(EnemyOzetteFrogAi *ai_ctrl)
{
    void *child;

    ai_ctrl->vtable = g_EnemyOzette_FrogAiVtable;
    child = ai_ctrl->state_spawn;
    if (child) {
        if (child)
            OV025_VCALL4_RELEASE(child);
        ai_ctrl->state_spawn = 0;
    }
    child = ai_ctrl->state_decide;
    if (child) {
        if (child)
            OV025_VCALL4_RELEASE(child);
        ai_ctrl->state_decide = 0;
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
    child = ai_ctrl->state_spit;
    if (child) {
        if (child)
            OV025_VCALL4_RELEASE(child);
        ai_ctrl->state_spit = 0;
    }
    child = ai_ctrl->state_tongue;
    if (child) {
        if (child)
            OV025_VCALL4_RELEASE(child);
        ai_ctrl->state_tongue = 0;
    }
    child = ai_ctrl->state_hop;
    if (child) {
        if (child)
            OV025_VCALL4_RELEASE(child);
        ai_ctrl->state_hop = 0;
    }
    child = ai_ctrl->state_turn;
    if (child) {
        if (child)
            OV025_VCALL4_RELEASE(child);
        ai_ctrl->state_turn = 0;
    }
    StageStateHost_DtorB(ai_ctrl);
    return ai_ctrl;
}
