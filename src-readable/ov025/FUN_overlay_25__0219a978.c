// FUN_overlay_25__0219a978 - readable. matched: src/ov025/FUN_overlay_25__0219a978.c
/* Deleting destructor for the Frog turn AI state. */
#define OV_SELF_0219A978
#include "psz_ov025.h"

char *EnemyOzette_FrogTurnDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
