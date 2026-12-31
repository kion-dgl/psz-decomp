// FUN_overlay_25__021996a8 - readable. matched: src/ov025/FUN_overlay_25__021996a8.c
/* Deleting destructor for the Seal breath attack AI state. */
#define OV_SELF_021996A8
#include "psz_ov025.h"

char *EnemyOzette_SealBreathDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
