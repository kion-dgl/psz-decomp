// FUN_overlay_30__02199140 - readable. matched: src/ov030/FUN_overlay_30__02199140.c
/* Construct the Eulad AI controller and allocate its six state machine objects. */
#define OV_SELF_02199140
#include "psz_ov030.h"

void *EnemyShrine_EuladAiCtor(EnemyShrineSimpleAi *ai)
{
    void *slot;
    StageStateHost_CtorA(ai);
    ai->vtable = OV030_PTR_VPTR(g_EnemyShrine_EuladAiVtable);
    ai->spawn_state = 0;
    ai->flinch_state = 0;
    ai->death_state = 0;
    ai->idle_state = 0;
    ai->move_state = 0;
    ai->attack_state = 0;
    ai->next_action = 0;
    ai->target_id = ENEMY_SHRINE_HANDLE_NONE;

    slot = psz_new(12);
    if (slot)
        slot = EnemyShrine_EuladSpawnStateCtor(slot);
    ai->spawn_state = slot;
    slot = psz_new(12);
    if (slot)
        slot = EnemyShrine_EuladFlinchStateCtor(slot);
    ai->flinch_state = slot;
    slot = psz_new(16);
    if (slot)
        slot = EnemyShrine_EuladDeathStateCtor(slot);
    ai->death_state = slot;
    slot = psz_new(16);
    if (slot)
        slot = EnemyShrine_EuladIdleStateCtor(slot);
    ai->idle_state = slot;
    slot = psz_new(32);
    if (slot)
        slot = EnemyShrine_EuladStrafeStateCtor(slot);
    ai->move_state = slot;
    slot = psz_new(12);
    if (slot)
        slot = EnemyShrine_EuladAttackStateCtor(slot);
    ai->attack_state = slot;
    return ai;
}
