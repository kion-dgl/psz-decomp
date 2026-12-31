// FUN_overlay_22__0219a048 - readable. matched: src/ov022/FUN_overlay_22__0219a048.c
/* Reset the sub-actor base vtable and release its aura node for derived destructors. */
#define OV_SELF_0219A048
#include "psz_ov022.h"

void *BossMech_SubBaseRelease(unsigned int *self)
{
    self[0]=((unsigned int)g_BossMech_SubBaseVtable);
    BossMech_SubReleaseAuraNode(self);
    return self;
}
