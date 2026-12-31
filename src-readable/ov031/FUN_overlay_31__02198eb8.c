// FUN_overlay_31__02198eb8 - readable. matched: src/ov031/FUN_overlay_31__02198eb8.c
/* Deleting destructor for the Blade death AI state. */
#define OV_SELF_02198EB8
#include "psz_ov031.h"

char *BossMother_BladeDeathDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
