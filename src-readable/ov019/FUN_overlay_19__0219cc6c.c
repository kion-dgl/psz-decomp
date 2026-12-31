// FUN_overlay_19__0219cc6c - readable. matched: src/ov019/FUN_overlay_19__0219cc6c.c
/* Deleting destructor for Dark Falz's ground-pillar AI state. */
#define OV_SELF_0219CC6C
#include "psz_ov019.h"

char *BossDarkFalz_GroundPillarStateDeletingDtor(char *state)
{
    psz_delete(state);
    return state;
}
