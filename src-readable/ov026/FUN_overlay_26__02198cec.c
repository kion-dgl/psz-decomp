// FUN_overlay_26__02198cec - readable. matched: src/ov026/FUN_overlay_26__02198cec.c
/* Construct the Reyhound actor (kind 18), install its vtable, and clear animation event flags. */
#define OV_SELF_02198CEC
#include "psz_ov026.h"

void *EnemyRioh_ReyhoundCtor(EnemyRiohWolfActor *actor, void *owner)
{
    EnemyActor_Ctor(actor, OV_U32(owner), ENEMY_RIOH_REYHOUND_KIND);
    actor->vtable = g_EnemyRioh_ReyhoundActorVtable;
    actor->anim_event_flags = 0;
    return actor;
}
