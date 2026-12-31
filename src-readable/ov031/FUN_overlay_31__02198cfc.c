// FUN_overlay_31__02198cfc - readable. matched: src/ov031/FUN_overlay_31__02198cfc.c
/* Deleting destructor for the Blade entry AI state. */
#define OV_SELF_02198CFC
#include "psz_ov031.h"

char *BossMother_BladeEntryDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
