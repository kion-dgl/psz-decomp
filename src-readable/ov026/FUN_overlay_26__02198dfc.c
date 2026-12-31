// FUN_overlay_26__02198dfc - readable. matched: src/ov026/FUN_overlay_26__02198dfc.c
/* Construct the Reyhound AI controller and allocate its seven state objects. */
#define OV_SELF_02198DFC
#include "psz_ov026.h"

void *EnemyRioh_ReyhoundAiCtor(EnemyRiohReyhoundAi *ai_ctrl)
{
    void *alloc;
    StageStateHost_CtorA(ai_ctrl);
    ai_ctrl->vtable = g_EnemyRioh_ReyhoundAiVtable;
    ai_ctrl->state_spawn = 0;
    ai_ctrl->state_strafe = 0;
    ai_ctrl->state_wait = 0;
    ai_ctrl->state_circle = 0;
    ai_ctrl->state_lunge = 0;
    ai_ctrl->state_flinch = 0;
    ai_ctrl->state_death = 0;
    ai_ctrl->target_handle = ENEMY_RIOH_HANDLE_NONE;
    ai_ctrl->reserved_50 = 0;
    alloc = psz_new(24);
    if (alloc)
        alloc = EnemyRioh_ReyhoundSpawnStateCtor(alloc);
    ai_ctrl->state_spawn = alloc;
    alloc = psz_new(36);
    if (alloc)
        alloc = EnemyRioh_ReyhoundStrafeStateCtor(alloc);
    ai_ctrl->state_strafe = alloc;
    alloc = psz_new(16);
    if (alloc)
        alloc = EnemyRioh_ReyhoundCircleStateCtor(alloc);
    ai_ctrl->state_circle = alloc;
    alloc = psz_new(20);
    if (alloc)
        alloc = EnemyRioh_ReyhoundWaitStateCtor(alloc);
    ai_ctrl->state_wait = alloc;
    alloc = psz_new(36);
    if (alloc)
        alloc = EnemyRioh_ReyhoundLungeStateCtor(alloc);
    ai_ctrl->state_lunge = alloc;
    alloc = psz_new(12);
    if (alloc)
        alloc = EnemyRioh_ReyhoundFlinchStateCtor(alloc);
    ai_ctrl->state_flinch = alloc;
    alloc = psz_new(16);
    if (alloc)
        alloc = EnemyRioh_ReyhoundDeathStateCtor(alloc);
    ai_ctrl->state_death = alloc;
    return ai_ctrl;
}
