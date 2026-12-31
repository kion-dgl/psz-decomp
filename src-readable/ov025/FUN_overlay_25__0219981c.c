// FUN_overlay_25__0219981c - readable. matched: src/ov025/FUN_overlay_25__0219981c.c
/* Deleting destructor for the Seal spin-dash AI state. */
#define OV_SELF_0219981C
#include "psz_ov025.h"

char *EnemyOzette_SealSpinDashDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
