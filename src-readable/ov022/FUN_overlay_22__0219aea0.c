// FUN_overlay_22__0219aea0 - readable. matched: src/ov022/FUN_overlay_22__0219aea0.c
/* Release a field prop/effect handle stored in the given slot and reset it to invalid. */
#define OV_SELF_0219AEA0
#include "psz_ov022.h"

void BossMech_SubReleaseEffect(void **p,unsigned int *slot)
{
    unsigned int empty=g_InvalidPropHandle;
    if(*slot!=empty) {
        FieldHandleTable_ReleaseEntry(p[1],*slot);
        *slot=empty;
    }
}
