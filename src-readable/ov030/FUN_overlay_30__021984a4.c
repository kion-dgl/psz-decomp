// FUN_overlay_30__021984a4 - readable. matched: src/ov030/FUN_overlay_30__021984a4.c
/* Construct an Eulid actor and install its virtual table. */
#define OV_SELF_021984A4
#include "psz_ov030.h"

void *EnemyShrine_EulidActorCtor(EnemyShrineActor *actor, unsigned int manager, unsigned int species_id)
{
    EnemyActor_Ctor(actor, manager, species_id);
    actor->vtable = OV030_PTR_VPTR(g_EnemyShrine_EulidActorVtable);
    return actor;
}
