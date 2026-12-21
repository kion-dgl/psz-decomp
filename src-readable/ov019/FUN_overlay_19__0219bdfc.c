// FUN_overlay_19__0219bdfc - readable. matched: src/ov019/FUN_overlay_19__0219bdfc.c
/* Deleting destructor for Dark Falz's crystal-laser AI state. */
#define OV_SELF_0219BDFC
#include "psz_ov019.h"

char *BossDarkFalz_CrystalLaserDeletingDtor(char *state)
{
    psz_delete(state);
    return state;
}
