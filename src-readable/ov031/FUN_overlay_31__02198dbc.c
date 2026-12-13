// FUN_overlay_31__02198dbc - readable. matched: src/ov031/FUN_overlay_31__02198dbc.c
/* Deleting destructor for the Blade combo AI state. */
#define OV_SELF_02198DBC
#include "psz_ov031.h"

char *BossMother_BladeComboDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
