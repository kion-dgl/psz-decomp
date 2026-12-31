// FUN_overlay_22__0219af24 - readable. matched: src/ov022/FUN_overlay_22__0219af24.c
/* Set or clear a control flag bit on an active field prop/effect handle. */
#define OV_SELF_0219AF24
#include "psz_ov022.h"

void BossMech_SubSetEffectBit(void **p,int handle,int bit,int enable)
{
    unsigned int *c=HandleTable_ResolveObject(p[1],handle);
    if(c) {
        if(enable)c[57]|=1u<<bit;
        else c[57]&=~(1u<<bit);
    }
}
