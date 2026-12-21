// FUN_overlay_26__0219a818 - readable. matched: src/ov026/FUN_overlay_26__0219a818.c
/* Destruct and free the Stagg AI controller and all seven owned states. */
#define OV_SELF_0219A818
#include "psz_ov026.h"

void *EnemyRioh_StaggAiDeletingDtor(EnemyRiohStaggAi *ai_ctrl)
{
    void *child;
    ai_ctrl->vtable = g_EnemyRioh_StaggAiVtable;
    child = ai_ctrl->state_spawn;
    if (child) {
        if (child)
            OV026_VCALL4_RELEASE(child);
        ai_ctrl->state_spawn = 0;
    }
    child = ai_ctrl->state_evade;
    if (child) {
        if (child)
            OV026_VCALL4_RELEASE(child);
        ai_ctrl->state_evade = 0;
    }
    child = ai_ctrl->state_circle;
    if (child) {
        if (child)
            OV026_VCALL4_RELEASE(child);
        ai_ctrl->state_circle = 0;
    }
    child = ai_ctrl->state_idle;
    if (child) {
        if (child)
            OV026_VCALL4_RELEASE(child);
        ai_ctrl->state_idle = 0;
    }
    child = ai_ctrl->state_attack;
    if (child) {
        if (child)
            OV026_VCALL4_RELEASE(child);
        ai_ctrl->state_attack = 0;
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
    psz_delete(ai_ctrl);
    return ai_ctrl;
}
