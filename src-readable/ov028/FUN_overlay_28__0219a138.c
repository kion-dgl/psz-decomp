// FUN_overlay_28__0219a138 - readable. matched: src/ov028/FUN_overlay_28__0219a138.c
/* Construct the Bolix actor in armored shell mode with initial hit parts and slot 4 anim. */
#define OV_SELF_0219A138
#include "psz_ov028.h"

void *EnemyParu_BolixCtor(EnemyParuBolixActor *actor, unsigned int actor_id, unsigned int res_id)
{
    EnemyActor_Ctor(actor, actor_id, res_id);
    actor->vtable = g_EnemyParu_BolixActorVtable;
    actor->armored_mode = 1;
    actor->move_flags = 0;
    G9EnemyPart_SetHitFlag(actor, 1, 1);
    G9EnemyPart_SetHitFlag(actor, 0, 0);
    StageActorTable_BindSlotAnim(actor, 0, 4, 0, 0);
    StageActor_SetModelSlot(actor, 0, 4, 0);
    return actor;
}
