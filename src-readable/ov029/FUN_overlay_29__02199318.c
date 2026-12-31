// FUN_overlay_29__02199318 - readable. matched: src/ov029/FUN_overlay_29__02199318.c
/* Construct a Korse actor and register Akorse as the squad leader when species is 36. */
#define OV_SELF_02199318
#include "psz_ov029.h"

void *EnemyArca_KorseCtor(EnemyArcaKorseActor *actor, int actor_id, int species_id)
{
    EnemyActor_Ctor(actor, actor_id, species_id);
    actor->vtable = OV029_PTR_VPTR(g_EnemyArca_KorseActorVt);
    actor->is_leader = 0;
    actor->self_destruct_armed = 0;
    if (species_id == ENEMY_ARCA_SPECIES_AKORSE) {
        actor->is_leader = 1;
        g_EnemyArca_KorseLeaderId = actor->actor_id;
        g_EnemyArca_KorseOrder.command = 0;
    }
    return actor;
}
