// FUN_overlay_31__0219bae8 - readable. matched: src/ov031/FUN_overlay_31__0219bae8.c
/* Construct the Mother Core AI state machine controller and allocate its ten states. */
#define OV_SELF_0219BAE8
#include "psz_ov031.h"

void *BossMother_CoreAiCtor(BossMotherCoreAi *ai)
{
    void *state;

    StageStateHost_CtorA(ai);
    ai->vtable = g_BossMother_CoreAiVtable;
    ai->st_intro = 0;
    ai->st_death = 0;
    ai->st_flinch = 0;
    ai->st_idle = 0;
    ai->st_cast = 0;
    ai->st_rage = 0;
    ai->st_summon = 0;
    ai->st_meteor = 0;
    ai->st_swipe = 0;
    ai->st_beam = 0;
    ai->pending_cmd = 0;
    ai->active_cmd = 0;
    ai->target_handle = BOSS_MOTHER_HANDLE_NONE;
    ai->stagger_hp = -1;
    ai->aim_yaw = 0;
    ai->repeat_count = 0;
    ai->blade_count = 0;
    state = psz_new(16);
    if (state)
        state = BossMother_CoreIntroStateCtor(state);
    ai->st_intro = state;
    state = psz_new(16);
    if (state)
        state = BossMother_CoreDeathStateCtor(state);
    ai->st_death = state;
    state = psz_new(12);
    if (state)
        state = BossMother_CoreFlinchStateCtor(state);
    ai->st_flinch = state;
    state = psz_new(16);
    if (state)
        state = BossMother_CoreIdleStateCtor(state);
    ai->st_idle = state;
    state = psz_new(12);
    if (state)
        state = BossMother_CoreCastStateCtor(state);
    ai->st_cast = state;
    state = psz_new(12);
    if (state)
        state = BossMother_CoreRageStateCtor(state);
    ai->st_rage = state;
    state = psz_new(12);
    if (state)
        state = BossMother_CoreSummonStateCtor(state);
    ai->st_summon = state;
    state = psz_new(12);
    if (state)
        state = BossMother_CoreMeteorStateCtor(state);
    ai->st_meteor = state;
    state = psz_new(12);
    if (state)
        state = BossMother_CoreSwipeStateCtor(state);
    ai->st_swipe = state;
    state = psz_new(12);
    if (state)
        state = BossMother_CoreBeamStateCtor(state);
    ai->st_beam = state;
    return ai;
}
