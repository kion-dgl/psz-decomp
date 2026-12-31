// FUN_overlay_29__02198824 - readable. matched: src/ov029/FUN_overlay_29__02198824.c
/* Deleting destructor for a Finjer actor. */
#define OV_SELF_02198824
#include "psz_ov029.h"

void *EnemyArca_FinjerDelDtor(EnemyArcaFinjerActor *actor)
{
    actor->vtable = OV029_PTR_VPTR(g_EnemyArca_FinjerActorVt);
    FieldHandleTable_ReleaseEntry(actor, actor->boost_fx_handle);
    StageActor_BaseDtorV5(actor);
    psz_delete(actor);
    return actor;
}
