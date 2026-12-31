// FUN_overlay_19__0219be84 - readable. matched: src/ov019/FUN_overlay_19__0219be84.c
/* Deleting destructor for Dark Falz's flinch AI state. */
#define OV_SELF_0219BE84
#include "psz_ov019.h"

char *BossDarkFalz_FlinchStateDeletingDtor(char *state)
{
    psz_delete(state);
    return state;
}
