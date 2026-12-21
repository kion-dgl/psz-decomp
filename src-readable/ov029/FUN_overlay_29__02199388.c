// FUN_overlay_29__02199388 - readable. matched: src/ov029/FUN_overlay_29__02199388.c
/* Deleting destructor for a Korse actor. */
#define OV_SELF_02199388
#include "psz_ov029.h"

void *EnemyArca_KorseDelDtor(EnemyArcaKorseActor *actor)
{
    actor->vtable = OV029_PTR_VPTR(g_EnemyArca_KorseActorVt);
    if (actor->is_leader == 1)
        g_EnemyArca_KorseLeaderId = ENEMY_ARCA_HANDLE_NONE;
    StageActor_BaseDtorV5(actor);
    psz_delete(actor);
    return actor;
}
