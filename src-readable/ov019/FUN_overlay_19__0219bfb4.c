// FUN_overlay_19__0219bfb4 - readable. matched: src/ov019/FUN_overlay_19__0219bfb4.c
/* Deleting destructor for Dark Falz's death AI state. */
#define OV_SELF_0219BFB4
#include "psz_ov019.h"

char *BossDarkFalz_DeathStateDeletingDtor(char *state)
{
    psz_delete(state);
    return state;
}
