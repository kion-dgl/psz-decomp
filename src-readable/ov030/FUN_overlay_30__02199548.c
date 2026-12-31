// FUN_overlay_30__02199548 - readable. matched: src/ov030/FUN_overlay_30__02199548.c
/* Base destructor for a Phobos actor: release boomerang blade state and base actor. */
#define OV_SELF_02199548
#include "psz_ov030.h"

void *EnemyShrine_PhobosActorDtor(EnemyShrinePhobosActor *actor)
{
    actor->vtable = OV030_PTR_VPTR(g_EnemyShrine_PhobosActorVtable);
    EnemyShrine_PhobosBladeFree(actor);
    StageActor_BaseDtorV5(actor);
    return actor;
}
