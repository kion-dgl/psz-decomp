// FUN_overlay_22__0219f8d0 - readable. matched: src/ov022/FUN_overlay_22__0219f8d0.c
/* Release an orb projectile from the manager and free its memory. */
#define OV_SELF_0219F8D0
#include "psz_ov022.h"

char *BossMech_OrbProjDeletingDtor(char *self)
{
    BossMech_ProjBaseRelease(self);
    psz_delete(self);
    return self;
}
