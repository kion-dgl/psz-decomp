// FUN_overlay_24__0219a2b4 - readable. matched: src/ov024/FUN_overlay_24__0219a2b4.c
/* Destroy and free a Lizard enemy actor. */
#define OV_SELF_0219A2B4
#include "psz_ov024.h"

void *EnemyGurhacia_LizardActor_DeletingDtor(void *actor)
{
    StageActor_BaseDtorV5(actor);
    psz_delete(actor);
    return actor;
}
