// FUN_overlay_19__0219c414 - readable. matched: src/ov019/FUN_overlay_19__0219c414.c
/* Deleting destructor for Dark Falz's altitude-shift AI state. */
#define OV_SELF_0219C414
#include "psz_ov019.h"

char *BossDarkFalz_AltShiftDeletingDtor(char *state)
{
    psz_delete(state);
    return state;
}
