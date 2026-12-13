// FUN_overlay_24__0219ac1c - readable. matched: src/ov024/FUN_overlay_24__0219ac1c.c
/* Destroy and free a Vulture enemy actor. */
#define OV_SELF_0219AC1C
#include "psz_ov024.h"

void *EnemyGurhacia_VultureActor_DeletingDtor(void *actor)
{
    StageActor_BaseDtorV5(actor);
    psz_delete(actor);
    return actor;
}
