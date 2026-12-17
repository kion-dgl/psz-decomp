// FUN_overlay_25__02199828 - readable. matched: src/ov025/FUN_overlay_25__02199828.c
/* Construct a Frog enemy actor, zero projectile vectors, reset handles, and store variant. */
#define OV_SELF_02199828
#include "psz_ov025.h"

void *EnemyOzette_FrogCtor(EnemyOzetteFrogActor *actor, int actor_id, int species_kind)
{
    EnemyActor_Ctor(actor, OV_U32(actor_id), species_kind);
    actor->vtable = g_EnemyOzette_FrogActorVtable;
    actor->hop_vel = g_EnemyOzette_ZeroVec3.value;
    actor->spit_collider_handle = ENEMY_OZETTE_HANDLE_NONE;
    actor->spit_fx_handle = ENEMY_OZETTE_HANDLE_NONE;
    actor->spit_col_pos = g_EnemyOzette_ZeroVec3.value;
    actor->spit_fx_pos = g_EnemyOzette_ZeroVec3.value;
    actor->spit_col_vel = g_EnemyOzette_ZeroVec3.value;
    actor->spit_fx_vel = g_EnemyOzette_ZeroVec3.value;
    actor->spit_state = 0;
    actor->variant = species_kind - ENEMY_OZETTE_FROG_BASE_KIND;
    return actor;
}
