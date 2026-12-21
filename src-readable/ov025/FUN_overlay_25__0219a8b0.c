// FUN_overlay_25__0219a8b0 - readable. matched: src/ov025/FUN_overlay_25__0219a8b0.c
/* Deleting destructor for the Frog spit attack AI state. */
#define OV_SELF_0219A8B0
#include "psz_ov025.h"

char *EnemyOzette_FrogSpitDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
