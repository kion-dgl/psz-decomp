// FUN_overlay_27__0219aa9c - readable. matched: src/ov027/FUN_overlay_27__0219aa9c.c
/* Construct the Bat actor and install its vtable. */
#define OV_SELF_0219AA9C
#include "psz_ov027.h"

void *EnemyMakara_BatCtor(EnemyMakaraBatActor *actor, unsigned int owner_id, unsigned int enemy_kind)
{
    EnemyActor_Ctor(actor, owner_id, enemy_kind);
    actor->vtable = g_EnemyMakara_BatActorVtable;
    return actor;
}
