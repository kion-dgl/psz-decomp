// FUN_overlay_26__0219a658 - readable. matched: src/ov026/FUN_overlay_26__0219a658.c
/* Construct the Stagg AI controller and allocate its seven state objects. */
#define OV_SELF_0219A658
#include "psz_ov026.h"

void *EnemyRioh_StaggAiCtor(EnemyRiohStaggAi *ai_ctrl)
{
    void *alloc;
    StageStateHost_CtorA(ai_ctrl);
    ai_ctrl->vtable = g_EnemyRioh_StaggAiVtable;
    ai_ctrl->state_spawn = 0;
    ai_ctrl->state_evade = 0;
    ai_ctrl->state_idle = 0;
    ai_ctrl->state_circle = 0;
    ai_ctrl->state_attack = 0;
    ai_ctrl->state_flinch = 0;
    ai_ctrl->state_death = 0;
    ai_ctrl->target_handle = ENEMY_RIOH_HANDLE_NONE;
    ai_ctrl->attacked_flag = 0;
    ai_ctrl->attack_kind = 0;
    ai_ctrl->evade_count = 0;
    alloc = psz_new(24);
    if (alloc)
        alloc = EnemyRioh_StaggSpawnStateCtor(alloc);
    ai_ctrl->state_spawn = alloc;
    alloc = psz_new(36);
    if (alloc)
        alloc = EnemyRioh_StaggEvadeStateCtor(alloc);
    ai_ctrl->state_evade = alloc;
    alloc = psz_new(16);
    if (alloc)
        alloc = EnemyRioh_StaggCircleStateCtor(alloc);
    ai_ctrl->state_circle = alloc;
    alloc = psz_new(20);
    if (alloc)
        alloc = EnemyRioh_StaggIdleStateCtor(alloc);
    ai_ctrl->state_idle = alloc;
    alloc = psz_new(36);
    if (alloc)
        alloc = EnemyRioh_StaggAttackStateCtor(alloc);
    ai_ctrl->state_attack = alloc;
    alloc = psz_new(12);
    if (alloc)
        alloc = EnemyRioh_StaggFlinchStateCtor(alloc);
    ai_ctrl->state_flinch = alloc;
    alloc = psz_new(16);
    if (alloc)
        alloc = EnemyRioh_StaggDeathStateCtor(alloc);
    ai_ctrl->state_death = alloc;
    return ai_ctrl;
}
