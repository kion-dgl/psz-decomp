// FUN_overlay_30__02199564 - readable. matched: src/ov030/FUN_overlay_30__02199564.c
/* Deleting destructor for a Phobos actor. */
#define OV_SELF_02199564
#include "psz_ov030.h"

void *EnemyShrine_PhobosActorDelDtor(EnemyShrinePhobosActor *actor)
{
    actor->vtable = OV030_PTR_VPTR(g_EnemyShrine_PhobosActorVtable);
    EnemyShrine_PhobosBladeFree(actor);
    StageActor_BaseDtorV5(actor);
    psz_delete(actor);
    return actor;
}
