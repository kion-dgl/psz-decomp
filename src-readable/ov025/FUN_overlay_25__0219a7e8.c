// FUN_overlay_25__0219a7e8 - readable. matched: src/ov025/FUN_overlay_25__0219a7e8.c
/* Deleting destructor for the Frog death AI state. */
#define OV_SELF_0219A7E8
#include "psz_ov025.h"

char *EnemyOzette_FrogDeathDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
