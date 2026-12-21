// FUN_overlay_31__02199434 - readable. matched: src/ov031/FUN_overlay_31__02199434.c
/* Deleting destructor for the Blade jump AI state. */
#define OV_SELF_02199434
#include "psz_ov031.h"

char *BossMother_BladeJumpDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
