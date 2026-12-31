// FUN_overlay_23__021980ec - readable. matched: src/ov023/FUN_overlay_23__021980ec.c
/* Destroy and deallocate a Rappy actor instance. */
#define OV_SELF_021980EC
#include "psz_ov023.h"

char *EnemyTower_RappyDeletingDtor(char *actor_obj)
{
    StageActor_BaseDtorV5(actor_obj);
    psz_delete(actor_obj);
    return actor_obj;
}
