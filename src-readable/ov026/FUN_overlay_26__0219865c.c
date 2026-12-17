// FUN_overlay_26__0219865c - readable. matched: src/ov026/FUN_overlay_26__0219865c.c
/* Construct the Usanny actor base and install its derived vtable. */
#define OV_SELF_0219865C
#include "psz_ov026.h"

void *EnemyRioh_UsannyCtor(EnemyRiohBaseActor *actor, unsigned int owner, unsigned int species_kind)
{
    EnemyActor_Ctor(actor, owner, species_kind);
    actor->vtable = g_EnemyRioh_UsannyActorVtable;
    return actor;
}
