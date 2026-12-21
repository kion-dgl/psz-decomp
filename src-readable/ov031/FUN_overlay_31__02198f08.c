// FUN_overlay_31__02198f08 - readable. matched: src/ov031/FUN_overlay_31__02198f08.c
/* Deleting destructor for the Blade flinch AI state. */
#define OV_SELF_02198F08
#include "psz_ov031.h"

char *BossMother_BladeFlinchDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
