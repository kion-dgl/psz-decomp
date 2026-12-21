// FUN_overlay_26__02199824 - readable. matched: src/ov026/FUN_overlay_26__02199824.c
/* Construct the Hildegigas AI controller and allocate its eight state objects. */
#define OV_SELF_02199824
#include "psz_ov026.h"

void *EnemyRioh_HildegigasAiCtor(EnemyRiohHildegigasAi *ai_ctrl)
{
    void *alloc;
    StageStateHost_CtorA(ai_ctrl);
    ai_ctrl->vtable = g_EnemyRioh_HildegigasAiVtable;
    ai_ctrl->state_spawn = 0;
    ai_ctrl->state_punch = 0;
    ai_ctrl->state_flinch = 0;
    ai_ctrl->state_death = 0;
    ai_ctrl->state_leap = 0;
    ai_ctrl->state_rush = 0;
    ai_ctrl->state_idle = 0;
    ai_ctrl->state_chase = 0;
    ai_ctrl->target_handle = ENEMY_RIOH_HANDLE_NONE;
    ai_ctrl->hp_trigger_mask = 0;
    alloc = psz_new(12);
    if (alloc)
        alloc = EnemyRioh_HildegigasSpawnStateCtor(alloc);
    ai_ctrl->state_spawn = alloc;
    alloc = psz_new(24);
    if (alloc)
        alloc = EnemyRioh_HildegigasPunchStateCtor(alloc);
    ai_ctrl->state_punch = alloc;
    alloc = psz_new(12);
    if (alloc)
        alloc = EnemyRioh_HildegigasFlinchStateCtor(alloc);
    ai_ctrl->state_flinch = alloc;
    alloc = psz_new(16);
    if (alloc)
        alloc = EnemyRioh_HildegigasDeathStateCtor(alloc);
    ai_ctrl->state_death = alloc;
    alloc = psz_new(36);
    if (alloc)
        alloc = EnemyRioh_HildegigasLeapStateCtor(alloc);
    ai_ctrl->state_leap = alloc;
    alloc = psz_new(40);
    if (alloc)
        alloc = EnemyRioh_HildegigasRushStateCtor(alloc);
    ai_ctrl->state_rush = alloc;
    alloc = psz_new(20);
    if (alloc)
        alloc = EnemyRioh_HildegigasIdleStateCtor(alloc);
    ai_ctrl->state_idle = alloc;
    alloc = psz_new(12);
    if (alloc)
        alloc = EnemyRioh_HildegigasChaseStateCtor(alloc);
    ai_ctrl->state_chase = alloc;
    return ai_ctrl;
}
