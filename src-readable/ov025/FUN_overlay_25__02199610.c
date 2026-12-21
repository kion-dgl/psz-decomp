// FUN_overlay_25__02199610 - readable. matched: src/ov025/FUN_overlay_25__02199610.c
/* Deleting destructor for the Seal death AI state. */
#define OV_SELF_02199610
#include "psz_ov025.h"

char *EnemyOzette_SealDeathDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
