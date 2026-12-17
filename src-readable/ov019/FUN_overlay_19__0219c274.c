// FUN_overlay_19__0219c274 - readable. matched: src/ov019/FUN_overlay_19__0219c274.c
/* Deleting destructor for Dark Falz's orb-and-meteor AI state. */
#define OV_SELF_0219C274
#include "psz_ov019.h"

char *BossDarkFalz_OrbMeteorDeletingDtor(char *state)
{
    psz_delete(state);
    return state;
}
