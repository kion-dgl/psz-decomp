// FUN_overlay_25__02199540 - readable. matched: src/ov025/FUN_overlay_25__02199540.c
/* Deleting destructor for the Seal chase AI state. */
#define OV_SELF_02199540
#include "psz_ov025.h"

char *EnemyOzette_SealChaseDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
