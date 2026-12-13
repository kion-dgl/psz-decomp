// FUN_overlay_31__0219aca4 - readable. matched: src/ov031/FUN_overlay_31__0219aca4.c
/* Deleting destructor for the Mother Core death AI state. */
#define OV_SELF_0219ACA4
#include "psz_ov031.h"

char *BossMother_CoreDeathDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
