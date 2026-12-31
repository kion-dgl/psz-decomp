// FUN_overlay_24__0219915c - readable. matched: src/ov024/FUN_overlay_24__0219915c.c
/* Destroy and free a Lion enemy actor. */
#define OV_SELF_0219915C
#include "psz_ov024.h"

void *EnemyGurhacia_LionActor_DeletingDtor(void *actor)
{
    StageActor_BaseDtorV5(actor);
    psz_delete(actor);
    return actor;
}
