// FUN_overlay_24__02198f74 - readable. matched: src/ov024/FUN_overlay_24__02198f74.c
/* Construct a Lion enemy actor, install its vtable, and zero its recoil velocity. */
#define OV_SELF_02198F74
#include "psz_ov024.h"

void *EnemyGurhacia_LionActor_Ctor(EnemyGurhaciaLionActor *actor, int mgr_id, int enemy_kind)
{
    EnemyActor_Ctor(actor, OV_U32(mgr_id), OV_U32(enemy_kind));
    actor->vtable = g_EnemyGurhacia_LionActorVtable;
    actor->recoil_timer = 0;
    actor->recoil_vel = g_EnemyGurhacia_ZeroVec3;
    return actor;
}
