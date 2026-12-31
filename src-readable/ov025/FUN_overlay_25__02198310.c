// FUN_overlay_25__02198310 - readable. matched: src/ov025/FUN_overlay_25__02198310.c
/* Deleting destructor for a Roc enemy actor. */
#define OV_SELF_02198310
#include "psz_ov025.h"

char *EnemyOzette_RocDeletingDtor(char *actor)
{
    StageActor_BaseDtorV5(actor);
    psz_delete(actor);
    return actor;
}
