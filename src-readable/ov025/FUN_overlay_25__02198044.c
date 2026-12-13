// FUN_overlay_25__02198044 - readable. matched: src/ov025/FUN_overlay_25__02198044.c
/* Deleting destructor for the Roc death AI state. */
#define OV_SELF_02198044
#include "psz_ov025.h"

char *EnemyOzette_RocDeathDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
