// FUN_overlay_24__0219b594 - readable. matched: src/ov024/FUN_overlay_24__0219b594.c
/* Construct a Hyena enemy actor, install its vtable, and clear its motion flags. */
#define OV_SELF_0219B594
#include "psz_ov024.h"

void *EnemyGurhacia_HyenaActor_Ctor(EnemyGurhaciaActorCommon *actor, unsigned int mgr_id, unsigned int enemy_kind)
{
    EnemyActor_Ctor(actor, mgr_id, enemy_kind);
    actor->vtable = g_EnemyGurhacia_HyenaActorVtable;
    actor->ext_flags = 0;
    return actor;
}
