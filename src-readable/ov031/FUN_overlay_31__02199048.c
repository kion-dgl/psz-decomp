// FUN_overlay_31__02199048 - readable. matched: src/ov031/FUN_overlay_31__02199048.c
/* Deleting destructor for the Blade turn AI state. */
#define OV_SELF_02199048
#include "psz_ov031.h"

char *BossMother_BladeTurnDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
