// FUN_overlay_22__0219aef4 - readable. matched: src/ov022/FUN_overlay_22__0219aef4.c
/* Set the yaw angle of an active field prop/effect and refresh its transform. */
#define OV_SELF_0219AEF4
#include "psz_ov022.h"

void BossMech_SubSetEffectYaw(void **p,unsigned int handle,unsigned short value)
{
    char *child=HandleTable_ResolveObject(p[1],handle);
    if(child) {
        *OV_PTR(unsigned short *, (child+ 106))=value;
        EffectNode_RefreshTransform(child);
    }
}
