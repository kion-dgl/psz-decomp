// FUN_overlay_25__0219a704 - readable. matched: src/ov025/FUN_overlay_25__0219a704.c
/* Deleting destructor for the Frog decision AI state. */
#define OV_SELF_0219A704
#include "psz_ov025.h"

char *EnemyOzette_FrogDecideDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
