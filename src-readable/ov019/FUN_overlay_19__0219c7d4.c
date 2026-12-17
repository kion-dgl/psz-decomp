// FUN_overlay_19__0219c7d4 - readable. matched: src/ov019/FUN_overlay_19__0219c7d4.c
/* Deleting destructor for Dark Falz's aerial swoop AI state. */
#define OV_SELF_0219C7D4
#include "psz_ov019.h"

char *BossDarkFalz_AerialSwoopDeletingDtor(char *state)
{
    psz_delete(state);
    return state;
}
