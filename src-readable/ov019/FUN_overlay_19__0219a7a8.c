// FUN_overlay_19__0219a7a8 - readable. matched: src/ov019/FUN_overlay_19__0219a7a8.c
/* Deleting destructor for a Dark Falz swoop trail effect sub-object. */
#define OV_SELF_0219A7A8
#include "psz_ov019.h"

char *BossDarkFalz_TrailFxDeletingDtor(char *trail_fx)
{
    psz_delete(trail_fx);
    return trail_fx;
}
