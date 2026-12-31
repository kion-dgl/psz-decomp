// FUN_overlay_25__02198b54 - readable. matched: src/ov025/FUN_overlay_25__02198b54.c
/* Deleting destructor for the Seal idle AI state. */
#define OV_SELF_02198B54
#include "psz_ov025.h"

char *EnemyOzette_SealIdleDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
