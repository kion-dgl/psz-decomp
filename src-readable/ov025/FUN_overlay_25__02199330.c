// FUN_overlay_25__02199330 - readable. matched: src/ov025/FUN_overlay_25__02199330.c
/* Deleting destructor for the Seal spawn AI state. */
#define OV_SELF_02199330
#include "psz_ov025.h"

char *EnemyOzette_SealSpawnDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
