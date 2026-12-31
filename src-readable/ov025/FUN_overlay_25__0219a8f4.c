// FUN_overlay_25__0219a8f4 - readable. matched: src/ov025/FUN_overlay_25__0219a8f4.c
/* Deleting destructor for the Frog hop AI state. */
#define OV_SELF_0219A8F4
#include "psz_ov025.h"

char *EnemyOzette_FrogHopDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
