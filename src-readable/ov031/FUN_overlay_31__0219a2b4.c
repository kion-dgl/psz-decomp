// FUN_overlay_31__0219a2b4 - readable. matched: src/ov031/FUN_overlay_31__0219a2b4.c
/* Construct the Blade AI state machine controller and allocate its eight states. */
#define OV_SELF_0219A2B4
#include "psz_ov031.h"

void *BossMother_BladeAiCtor(BossMotherBladeAi *ai)
{
    void *state;

    StageStateHost_CtorA(ai);
    ai->vtable = g_BossMother_BladeAiVtable;
    ai->st_entry = 0;
    ai->st_death = 0;
    ai->st_attack = 0;
    ai->st_idle = 0;
    ai->st_jump = 0;
    ai->st_turn = 0;
    ai->st_combo = 0;
    ai->st_flinch = 0;
    ai->pending_cmd = 0;
    ai->active_cmd = 0;
    ai->target_handle = BOSS_MOTHER_HANDLE_NONE;
    ai->target_cell = -1;
    ai->target_yaw = 0;
    ai->stagger_hp = -1;
    state = psz_new(36);
    if (state)
        state = BossMother_BladeEntryStateCtor(state);
    ai->st_entry = state;
    state = psz_new(16);
    if (state)
        state = BossMother_BladeDeathStateCtor(state);
    ai->st_death = state;
    state = psz_new(12);
    if (state)
        state = BossMother_BladeAttackStateCtor(state);
    ai->st_attack = state;
    state = psz_new(16);
    if (state)
        state = BossMother_BladeIdleStateCtor(state);
    ai->st_idle = state;
    state = psz_new(48);
    if (state)
        state = BossMother_BladeJumpStateCtor(state);
    ai->st_jump = state;
    state = psz_new(20);
    if (state)
        state = BossMother_BladeTurnStateCtor(state);
    ai->st_turn = state;
    state = psz_new(12);
    if (state)
        state = BossMother_BladeComboStateCtor(state);
    ai->st_combo = state;
    state = psz_new(12);
    if (state)
        state = BossMother_BladeFlinchStateCtor(state);
    ai->st_flinch = state;
    return ai;
}
