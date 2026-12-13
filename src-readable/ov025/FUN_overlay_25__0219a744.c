// FUN_overlay_25__0219a744 - readable. matched: src/ov025/FUN_overlay_25__0219a744.c
/* Deleting destructor for the Frog flinch AI state. */
#define OV_SELF_0219A744
#include "psz_ov025.h"

char *EnemyOzette_FrogFlinchDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
