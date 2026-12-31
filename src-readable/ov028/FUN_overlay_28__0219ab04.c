// FUN_overlay_28__0219ab04 - readable. matched: src/ov028/FUN_overlay_28__0219ab04.c
/* Destroy the Izmaela actor, releasing orb/blast effects and collider handles. */
#define OV_SELF_0219AB04
#include "psz_ov028.h"

void *EnemyParu_IzmaelaDtor(EnemyParuIzmaelaActor *actor)
{
    actor->vtable = g_EnemyParu_IzmaelaActorVtable;
    EnemyParu_IzmaelaReleaseOrbFx(actor);
    EnemyParu_IzmaelaReleaseBlastFx(actor);
    EnemyParu_IzmaelaReleaseBlastCol(actor);
    StageActor_BaseDtorV5(actor);
    return actor;
}
