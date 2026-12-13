// FUN_overlay_30__02198ea4 - readable. matched: src/ov030/FUN_overlay_30__02198ea4.c
/* Construct an Eulad actor and install its virtual table. */
#define OV_SELF_02198EA4
#include "psz_ov030.h"

void *EnemyShrine_EuladActorCtor(EnemyShrineActor *actor, unsigned int manager, unsigned int species_id)
{
    EnemyActor_Ctor(actor, manager, species_id);
    actor->vtable = OV030_PTR_VPTR(g_EnemyShrine_EuladActorVtable);
    return actor;
}
