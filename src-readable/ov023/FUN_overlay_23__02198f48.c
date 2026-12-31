// FUN_overlay_23__02198f48 - readable. matched: src/ov023/FUN_overlay_23__02198f48.c
/* Run the base stage-actor destructor for a Booma actor. */
#define OV_SELF_02198F48
#include "psz_ov023.h"

char *EnemyTower_BoomaDtor(char *actor_obj)
{
    StageActor_BaseDtorV5(actor_obj);
    return actor_obj;
}
