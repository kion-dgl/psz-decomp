// FUN_overlay_26__0219a44c - readable. matched: src/ov026/FUN_overlay_26__0219a44c.c
/* Construct the Stagg actor (kind 17), install its vtable, and clear animation event flags. */
#define OV_SELF_0219A44C
#include "psz_ov026.h"

void *EnemyRioh_StaggCtor(EnemyRiohWolfActor *actor, void *owner)
{
    EnemyActor_Ctor(actor, OV_U32(owner), ENEMY_RIOH_STAGG_KIND);
    actor->vtable = g_EnemyRioh_StaggActorVtable;
    actor->anim_event_flags = 0;
    return actor;
}
