// FUN_overlay_22__0219fd58 - readable. matched: src/ov022/FUN_overlay_22__0219fd58.c
/* Release a bolt projectile from the manager and free its memory. */
#define OV_SELF_0219FD58
#include "psz_ov022.h"

char *BossMech_BoltProjDeletingDtor(char *self)
{
    BossMech_ProjBaseRelease(self);
    psz_delete(self);
    return self;
}
