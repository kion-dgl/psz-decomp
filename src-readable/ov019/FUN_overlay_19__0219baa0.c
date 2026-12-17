// FUN_overlay_19__0219baa0 - readable. matched: src/ov019/FUN_overlay_19__0219baa0.c
/* Deleting destructor for Dark Falz's crystal-summon AI state. */
#define OV_SELF_0219BAA0
#include "psz_ov019.h"

char *BossDarkFalz_CrystalSummonDeletingDtor(char *state)
{
    psz_delete(state);
    return state;
}
