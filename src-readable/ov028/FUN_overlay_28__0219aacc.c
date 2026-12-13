// FUN_overlay_28__0219aacc - readable. matched: src/ov028/FUN_overlay_28__0219aacc.c
/* Construct the Izmaela actor, resetting orb/blast handles and zeroing orb velocity. */
#define OV_SELF_0219AACC
#include "psz_ov028.h"

void *EnemyParu_IzmaelaCtor(EnemyParuIzmaelaActor *actor, unsigned int actor_id, unsigned int res_id)
{
    EnemyActor_Ctor(actor, actor_id, res_id);
    actor->vtable = g_EnemyParu_IzmaelaActorVtable;
    actor->orb_fx_handle = ENEMY_PARU_HANDLE_NONE;
    actor->blast_fx_handle = ENEMY_PARU_HANDLE_NONE;
    actor->blast_col_handle = ENEMY_PARU_HANDLE_NONE;
    vec3_set(&actor->orb_vel, 0, 0, 0);
    return actor;
}
