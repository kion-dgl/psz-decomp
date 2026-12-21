// FUN_overlay_25__02198a30 - readable. matched: src/ov025/FUN_overlay_25__02198a30.c
/* Deleting destructor for the Roc spawn AI state. */
#define OV_SELF_02198A30
#include "psz_ov025.h"

char *EnemyOzette_RocSpawnDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
