// FUN_overlay_19__0219cd30 - readable. matched: src/ov019/FUN_overlay_19__0219cd30.c
/* Deleting destructor for Dark Falz's pursue AI state. */
#define OV_SELF_0219CD30
#include "psz_ov019.h"

char *BossDarkFalz_PursueStateDeletingDtor(char *state)
{
    psz_delete(state);
    return state;
}
