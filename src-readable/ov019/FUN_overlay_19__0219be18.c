// FUN_overlay_19__0219be18 - readable. matched: src/ov019/FUN_overlay_19__0219be18.c
/* Deleting destructor for Dark Falz's null AI state. */
#define OV_SELF_0219BE18
#include "psz_ov019.h"

char *BossDarkFalz_NullStateDeletingDtor(char *state)
{
    psz_delete(state);
    return state;
}
