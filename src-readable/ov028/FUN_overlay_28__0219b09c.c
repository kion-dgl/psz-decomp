// FUN_overlay_28__0219b09c - readable. matched: src/ov028/FUN_overlay_28__0219b09c.c
/* Spawn Izmaela's detonation damage collider at the active blast effect position. */
#define OV_SELF_0219B09C
#include "psz_ov028.h"

void EnemyParu_IzmaelaSpawnBlastCol(EnemyParuIzmaelaActor *actor)
{
    EnemyParuIzmaelaAi *ai;
    EnemyParu_IzmaelaReleaseBlastCol(actor);
    ai = OV_PTR(EnemyParuIzmaelaAi *, actor->ai_ctrl);
    if (ai->orb_armed) {
        EnemyParuEffectObj *blast_fx = OV_PTR(EnemyParuEffectObj *, HandleTable_ResolveObject(actor, actor->blast_fx_handle));
        if (blast_fx) {
            EnemyParuVec3 blast_pos = blast_fx->pos;
            actor->blast_col_handle = EffectPool_AllocSlot(actor, 1, 0, 0);
            ColliderPool_SetSlotPos(actor, actor->blast_col_handle, &blast_pos);
        }
    }
}
