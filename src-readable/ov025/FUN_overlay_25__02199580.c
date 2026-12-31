// FUN_overlay_25__02199580 - readable. matched: src/ov025/FUN_overlay_25__02199580.c
/* Deleting destructor for the Seal flinch AI state. */
#define OV_SELF_02199580
#include "psz_ov025.h"

char *EnemyOzette_SealFlinchDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
