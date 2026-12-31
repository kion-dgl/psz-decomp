// FUN_overlay_27__0219965c - readable. matched: src/ov027/FUN_overlay_27__0219965c.c
/* Construct the Armadillo actor, install its vtable, and reset roll-spin state. */
#define OV_SELF_0219965C
#include "psz_ov027.h"

EnemyMakaraArmadilloActor *EnemyMakara_ArmadilloCtor(EnemyMakaraArmadilloActor *actor, unsigned int owner_id, unsigned int enemy_kind)
{
    EnemyActor_Ctor(actor, owner_id, enemy_kind);
    actor->vtable = g_EnemyMakara_ArmadilloActorVtable;
    actor->roll_state = ENEMY_MAKARA_HANDLE_NONE;
    actor->roll_speed = 0;
    actor->roll_angle = 0;
    actor->stop_roll_req = 0;
    return actor;
}
