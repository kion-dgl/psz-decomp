// FUN_overlay_26__0219814c - readable. matched: src/ov026/FUN_overlay_26__0219814c.c
/* Destruct and free the Usanny AI controller and all seven owned states. */
#define OV_SELF_0219814C
#include "psz_ov026.h"

void *EnemyRioh_UsannyAiDeletingDtor(EnemyRiohUsannyAi *ai_ctrl)
{
    void *child;
    ai_ctrl->vtable = g_EnemyRioh_UsannyAiVtable;
    child = ai_ctrl->state_wander;
    if (child) {
        if (child)
            OV026_VCALL4_RELEASE(child);
        ai_ctrl->state_wander = 0;
    }
    child = ai_ctrl->state_chase;
    if (child) {
        if (child)
            OV026_VCALL4_RELEASE(child);
        ai_ctrl->state_chase = 0;
    }
    child = ai_ctrl->state_attack;
    if (child) {
        if (child)
            OV026_VCALL4_RELEASE(child);
        ai_ctrl->state_attack = 0;
    }
    child = ai_ctrl->state_death;
    if (child) {
        if (child)
            OV026_VCALL4_RELEASE(child);
        ai_ctrl->state_death = 0;
    }
    child = ai_ctrl->state_flinch;
    if (child) {
        if (child)
            OV026_VCALL4_RELEASE(child);
        ai_ctrl->state_flinch = 0;
    }
    child = ai_ctrl->state_idle;
    if (child) {
        if (child)
            OV026_VCALL4_RELEASE(child);
        ai_ctrl->state_idle = 0;
    }
    child = ai_ctrl->state_spawn;
    if (child) {
        if (child)
            OV026_VCALL4_RELEASE(child);
        ai_ctrl->state_spawn = 0;
    }
    StageStateHost_DtorB(ai_ctrl);
    psz_delete(ai_ctrl);
    return ai_ctrl;
}
