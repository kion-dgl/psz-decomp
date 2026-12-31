// FUN_overlay_25__0219a82c - readable. matched: src/ov025/FUN_overlay_25__0219a82c.c
/* Deleting destructor for the Frog tongue attack AI state. */
#define OV_SELF_0219A82C
#include "psz_ov025.h"

char *EnemyOzette_FrogTongueDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
