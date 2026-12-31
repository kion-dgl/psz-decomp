// FUN_overlay_29__0219935c - readable. matched: src/ov029/FUN_overlay_29__0219935c.c
/* Destruct a Korse actor and clear the global leader ID if this was Akorse. */
#define OV_SELF_0219935C
#include "psz_ov029.h"

void *EnemyArca_KorseDtor(EnemyArcaKorseActor *actor)
{
    actor->vtable = OV029_PTR_VPTR(g_EnemyArca_KorseActorVt);
    if (actor->is_leader == 1)
        g_EnemyArca_KorseLeaderId = ENEMY_ARCA_HANDLE_NONE;
    StageActor_BaseDtorV5(actor);
    return actor;
}
