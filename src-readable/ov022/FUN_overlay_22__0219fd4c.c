// FUN_overlay_22__0219fd4c - readable. matched: src/ov022/FUN_overlay_22__0219fd4c.c
/* Run the base projectile release helper for a bolt projectile. */
#define OV_SELF_0219FD4C
#include "psz_ov022.h"

char *BossMech_BoltProjDtor(char *self)
{
    BossMech_ProjBaseRelease(self);
    return self;
}
