// FUN_overlay_31__0219af58 - readable. matched: src/ov031/FUN_overlay_31__0219af58.c
/* Deleting destructor for the Mother Core idle AI state. */
#define OV_SELF_0219AF58
#include "psz_ov031.h"

char *BossMother_CoreIdleDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
