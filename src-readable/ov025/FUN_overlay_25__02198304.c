// FUN_overlay_25__02198304 - readable. matched: src/ov025/FUN_overlay_25__02198304.c
/* Non-deleting destructor for a Roc enemy actor. */
#define OV_SELF_02198304
#include "psz_ov025.h"

char *EnemyOzette_RocDtor(char *actor)
{
    StageActor_BaseDtorV5(actor);
    return actor;
}
