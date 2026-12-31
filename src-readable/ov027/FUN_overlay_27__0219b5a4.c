// FUN_overlay_27__0219b5a4 - readable. matched: src/ov027/FUN_overlay_27__0219b5a4.c
/* Construct the Tiger actor with species ID 25, install its vtable, and clear flags. */
#define OV_SELF_0219B5A4
#include "psz_ov027.h"

void *EnemyMakara_TigerCtor(EnemyMakaraTigerActor *actor, unsigned int owner_id)
{
    EnemyActor_Ctor(actor, owner_id, ENEMY_MAKARA_TIGER_SPECIES_ID);
    actor->vtable = g_EnemyMakara_TigerActorVtable;
    actor->tiger_flags = 0;
    return actor;
}
