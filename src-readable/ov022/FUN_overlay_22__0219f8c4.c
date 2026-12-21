// FUN_overlay_22__0219f8c4 - readable. matched: src/ov022/FUN_overlay_22__0219f8c4.c
/* Run the base projectile release helper for an orb projectile. */
#define OV_SELF_0219F8C4
#include "psz_ov022.h"

char *BossMech_OrbProjDtor(char *self)
{
    BossMech_ProjBaseRelease(self);
    return self;
}
