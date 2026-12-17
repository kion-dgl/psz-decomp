// FUN_overlay_22__0219aebc - readable. matched: src/ov022/FUN_overlay_22__0219aebc.c
/* Set the world position of an active field prop/effect by handle. */
#define OV_SELF_0219AEBC
#include "psz_ov022.h"

void BossMech_SubSetEffectPos(void **p,unsigned int handle,const BossMechVec3 *record)
{
    char *child=HandleTable_ResolveObject(p[1],handle);
    if(child)*(BossMechVec3 *)(child+ 92)=*record;
}
