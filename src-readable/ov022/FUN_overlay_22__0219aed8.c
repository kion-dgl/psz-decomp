// FUN_overlay_22__0219aed8 - readable. matched: src/ov022/FUN_overlay_22__0219aed8.c
/* Set the 3D scale vector of an active field prop/effect by handle. */
#define OV_SELF_0219AED8
#include "psz_ov022.h"

void BossMech_SubSetEffectScale(void **p,unsigned int handle,const BossMechVec3 *record)
{
    char *child=HandleTable_ResolveObject(p[1],handle);
    if(child)*(BossMechVec3 *)(child+ 80)=*record;
}
