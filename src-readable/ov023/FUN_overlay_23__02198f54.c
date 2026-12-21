// FUN_overlay_23__02198f54 - readable. matched: src/ov023/FUN_overlay_23__02198f54.c
/* Destroy and deallocate a Booma actor instance. */
#define OV_SELF_02198F54
#include "psz_ov023.h"

char *EnemyTower_BoomaDeletingDtor(char *actor_obj)
{
    StageActor_BaseDtorV5(actor_obj);
    psz_delete(actor_obj);
    return actor_obj;
}
