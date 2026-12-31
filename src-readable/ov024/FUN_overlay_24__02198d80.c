// FUN_overlay_24__02198d80 - readable. matched: src/ov024/FUN_overlay_24__02198d80.c
/* Construct a Snake enemy actor, install its vtable, and clear its motion flags. */
#define OV_SELF_02198D80
#include "psz_ov024.h"

void *EnemyGurhacia_SnakeActor_Ctor(EnemyGurhaciaActorCommon *actor, unsigned int mgr_id, unsigned int enemy_kind)
{
    EnemyActor_Ctor(actor, mgr_id, enemy_kind);
    actor->vtable = g_EnemyGurhacia_SnakeActorVtable;
    actor->ext_flags = 0;
    return actor;
}
