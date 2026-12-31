// FUN_overlay_25__02198218 - readable. matched: src/ov025/FUN_overlay_25__02198218.c
/* Deleting destructor for the Roc circling AI state. */
#define OV_SELF_02198218
#include "psz_ov025.h"

char *EnemyOzette_RocCircleDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
