// FUN_overlay_29__02198804 - readable. matched: src/ov029/FUN_overlay_29__02198804.c
/* Destruct a Finjer actor and release its boost effect handle. */
#define OV_SELF_02198804
#include "psz_ov029.h"

void *EnemyArca_FinjerDtor(EnemyArcaFinjerActor *actor)
{
    actor->vtable = OV029_PTR_VPTR(g_EnemyArca_FinjerActorVt);
    FieldHandleTable_ReleaseEntry(actor, actor->boost_fx_handle);
    StageActor_BaseDtorV5(actor);
    return actor;
}
