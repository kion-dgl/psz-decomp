// FUN_overlay_24__0219b68c - readable. matched: src/ov024/FUN_overlay_24__0219b68c.c
/* Destroy and free a Hyena enemy actor. */
#define OV_SELF_0219B68C
#include "psz_ov024.h"

void *EnemyGurhacia_HyenaActor_DeletingDtor(void *actor)
{
    StageActor_BaseDtorV5(actor);
    psz_delete(actor);
    return actor;
}
