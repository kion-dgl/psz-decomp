// FUN_overlay_22__0219a02c - readable. matched: src/ov022/FUN_overlay_22__0219a02c.c
/* Release the sub-actor base aura node and free the instance. */
#define OV_SELF_0219A02C
#include "psz_ov022.h"

void *BossMech_SubBaseDeletingDtor(unsigned int *p)
{
    p[0]=((unsigned int)g_BossMech_SubBaseVtable);
    BossMech_SubReleaseAuraNode(p);
    psz_delete(p);
    return p;
}
