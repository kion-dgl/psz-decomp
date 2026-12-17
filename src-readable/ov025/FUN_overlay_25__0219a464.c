// FUN_overlay_25__0219a464 - readable. matched: src/ov025/FUN_overlay_25__0219a464.c
/* Deleting destructor for the Frog spawn AI state. */
#define OV_SELF_0219A464
#include "psz_ov025.h"

char *EnemyOzette_FrogSpawnDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
