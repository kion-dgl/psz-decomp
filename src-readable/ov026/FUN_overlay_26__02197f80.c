// FUN_overlay_26__02197f80 - readable. matched: src/ov026/FUN_overlay_26__02197f80.c
/* Construct the Usanny AI controller and allocate its seven state objects. */
#define OV_SELF_02197F80
#include "psz_ov026.h"

void *EnemyRioh_UsannyAiCtor(EnemyRiohUsannyAi *ai_ctrl)
{
    void *alloc;
    StageStateHost_CtorA(ai_ctrl);
    ai_ctrl->vtable = g_EnemyRioh_UsannyAiVtable;
    ai_ctrl->state_spawn = 0;
    ai_ctrl->state_idle = 0;
    ai_ctrl->state_flinch = 0;
    ai_ctrl->state_death = 0;
    ai_ctrl->state_attack = 0;
    ai_ctrl->state_chase = 0;
    ai_ctrl->state_wander = 0;
    ai_ctrl->next_action = 0;
    ai_ctrl->target_handle = ENEMY_RIOH_HANDLE_NONE;
    alloc = psz_new(12);
    if (alloc)
        alloc = EnemyRioh_UsannySpawnStateCtor(alloc);
    ai_ctrl->state_spawn = alloc;
    alloc = psz_new(16);
    if (alloc)
        alloc = EnemyRioh_UsannyIdleStateCtor(alloc);
    ai_ctrl->state_idle = alloc;
    alloc = psz_new(12);
    if (alloc)
        alloc = EnemyRioh_UsannyFlinchStateCtor(alloc);
    ai_ctrl->state_flinch = alloc;
    alloc = psz_new(16);
    if (alloc)
        alloc = EnemyRioh_UsannyDeathStateCtor(alloc);
    ai_ctrl->state_death = alloc;
    alloc = psz_new(24);
    if (alloc)
        alloc = EnemyRioh_UsannyAttackStateCtor(alloc);
    ai_ctrl->state_attack = alloc;
    alloc = psz_new(16);
    if (alloc)
        alloc = EnemyRioh_UsannyChaseStateCtor(alloc);
    ai_ctrl->state_chase = alloc;
    alloc = psz_new(16);
    if (alloc)
        alloc = EnemyRioh_UsannyWanderStateCtor(alloc);
    ai_ctrl->state_wander = alloc;
    return ai_ctrl;
}
