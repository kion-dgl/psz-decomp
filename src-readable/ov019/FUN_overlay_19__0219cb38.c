// FUN_overlay_19__0219cb38 - readable. matched: src/ov019/FUN_overlay_19__0219cb38.c
/* Deleting destructor for Dark Falz's mega-beam AI state. */
#define OV_SELF_0219CB38
#include "psz_ov019.h"

char *BossDarkFalz_MegaBeamDeletingDtor(char *state)
{
    psz_delete(state);
    return state;
}
