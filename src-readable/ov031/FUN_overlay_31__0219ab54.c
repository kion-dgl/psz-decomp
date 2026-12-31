// FUN_overlay_31__0219ab54 - readable. matched: src/ov031/FUN_overlay_31__0219ab54.c
/* Deleting destructor for the Mother Core multi-hit beam AI state. */
#define OV_SELF_0219AB54
#include "psz_ov031.h"

char *BossMother_CoreBeamDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
