// FUN_overlay_30__0219868c - readable. matched: src/ov030/FUN_overlay_30__0219868c.c
/* Construct the Eulid AI controller and allocate its six state machine objects. */
#define OV_SELF_0219868C
#include "psz_ov030.h"

void *EnemyShrine_EulidAiCtor(EnemyShrineSimpleAi *ai)
{
    void *slot;
    StageStateHost_CtorA(ai);
    ai->vtable = OV030_PTR_VPTR(g_EnemyShrine_EulidAiVtable);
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
        slot = EnemyShrine_EulidSpawnStateCtor(slot);
    ai->spawn_state = slot;
    slot = psz_new(12);
    if (slot)
        slot = EnemyShrine_EulidFlinchStateCtor(slot);
    ai->flinch_state = slot;
    slot = psz_new(16);
    if (slot)
        slot = EnemyShrine_EulidDeathStateCtor(slot);
    ai->death_state = slot;
    slot = psz_new(16);
    if (slot)
        slot = EnemyShrine_EulidIdleStateCtor(slot);
    ai->idle_state = slot;
    slot = psz_new(20);
    if (slot)
        slot = EnemyShrine_EulidMoveStateCtor(slot);
    ai->move_state = slot;
    slot = psz_new(12);
    if (slot)
        slot = EnemyShrine_EulidAttackStateCtor(slot);
    ai->attack_state = slot;
    return ai;
}
