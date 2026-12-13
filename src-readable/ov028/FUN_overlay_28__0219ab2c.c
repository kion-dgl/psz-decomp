// FUN_overlay_28__0219ab2c - readable. matched: src/ov028/FUN_overlay_28__0219ab2c.c
/* Destroy and deallocate the Izmaela actor after releasing all orb and blast handles. */
#define OV_SELF_0219AB2C
#include "psz_ov028.h"

void *EnemyParu_IzmaelaDeletingDtor(EnemyParuIzmaelaActor *actor)
{
    actor->vtable = g_EnemyParu_IzmaelaActorVtable;
    EnemyParu_IzmaelaReleaseOrbFx(actor);
    EnemyParu_IzmaelaReleaseBlastFx(actor);
    EnemyParu_IzmaelaReleaseBlastCol(actor);
    StageActor_BaseDtorV5(actor);
    psz_delete(actor);
    return actor;
}
