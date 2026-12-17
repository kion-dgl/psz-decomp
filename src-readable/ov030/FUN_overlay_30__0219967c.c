// FUN_overlay_30__0219967c - readable. matched: src/ov030/FUN_overlay_30__0219967c.c
/* Construct the Phobos AI controller, seed timers/cooldowns, and allocate seven child states. */
#define OV_SELF_0219967C
#include "psz_ov030.h"

void *EnemyShrine_PhobosAiCtor(EnemyShrinePhobosAi *ai)
{
    void *slot;
    StageStateHost_CtorA(ai);
    ai->vtable = OV030_PTR_VPTR(g_EnemyShrine_PhobosAiVtable);
    ai->spawn_state = 0;
    ai->death_state = 0;
    ai->slash_state = 0;
    ai->bash_state = 0;
    ai->throw_state = 0;
    ai->dash_state = 0;
    ai->approach_state = 0;
    ai->retarget_timer = *g_EnemyShrine_ZeroFxVolatile;
    ai->target_id = ENEMY_SHRINE_HANDLE_NONE;
    ai->prev_status_kind = ENEMY_SHRINE_HANDLE_NONE;
    ai->sync_pending = 0;
    ai->in_melee_cone = 0;
    ai->melee_hold_timer = g_EnemyShrine_PhobosAiParams[0];
    ai->slash_cooldown = *g_EnemyShrine_ZeroFxVolatile;
    ai->bash_cooldown = *g_EnemyShrine_ZeroFxVolatile;
    ai->throw_cooldown = g_EnemyShrine_PhobosAiParams[8];
    ai->close_dmg_accum = 0;
    ai->far_dmg_accum = 0;
    ai->pending_dash_mode = 0;
    ai->pending_dash_dur = 0;
    ai->pending_dash_turn = 0;

    slot = psz_new(20);
    if (slot)
        slot = EnemyShrine_PhobosSpawnStateCtor(slot);
    ai->spawn_state = slot;
    slot = psz_new(12);
    if (slot)
        slot = EnemyShrine_PhobosDeathStateCtor(slot);
    ai->death_state = slot;
    slot = psz_new(12);
    if (slot)
        slot = EnemyShrine_PhobosSlashStateCtor(slot);
    ai->slash_state = slot;
    slot = psz_new(20);
    if (slot)
        slot = EnemyShrine_PhobosBashStateCtor(slot);
    ai->bash_state = slot;
    slot = psz_new(16);
    if (slot)
        slot = EnemyShrine_PhobosThrowStateCtor(slot);
    ai->throw_state = slot;
    slot = psz_new(32);
    if (slot)
        slot = EnemyShrine_PhobosDashStateCtor(slot);
    ai->dash_state = slot;
    slot = psz_new(12);
    if (slot)
        slot = EnemyShrine_PhobosApproachStateCtor(slot);
    ai->approach_state = slot;
    return ai;
}
