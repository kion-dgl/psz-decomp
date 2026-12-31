// FUN_overlay_31__021990e8 - readable. matched: src/ov031/FUN_overlay_31__021990e8.c
/* Deleting destructor for the Blade idle AI state. */
#define OV_SELF_021990E8
#include "psz_ov031.h"

char *BossMother_BladeIdleDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
