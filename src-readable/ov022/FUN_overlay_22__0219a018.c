// FUN_overlay_22__0219a018 - readable. matched: src/ov022/FUN_overlay_22__0219a018.c
/* Release the sub-actor base shadow aura node and restore base vtable. */
#define OV_SELF_0219A018
#include "psz_ov022.h"

void *BossMech_SubBaseDtor(unsigned int *self)
{
    self[0]=((unsigned int)g_BossMech_SubBaseVtable);
    BossMech_SubReleaseAuraNode(self);
    return self;
}
