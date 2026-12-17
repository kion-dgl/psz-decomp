// FUN_overlay_28__021990d0 - readable. matched: src/ov028/FUN_overlay_28__021990d0.c
/* Construct the Frunaked actor, install its vtable, and clear its breath effect handle. */
#define OV_SELF_021990D0
#include "psz_ov028.h"

void *EnemyParu_FrunakedCtor(EnemyParuFrunakedActor *actor, unsigned int actor_id, unsigned int res_id)
{
    EnemyActor_Ctor(actor, actor_id, res_id);
    actor->vtable = g_EnemyParu_FrunakedActorVtable;
    actor->breath_fx_handle = ENEMY_PARU_HANDLE_NONE;
    return actor;
}
