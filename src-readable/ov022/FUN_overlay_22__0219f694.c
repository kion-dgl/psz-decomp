// FUN_overlay_22__0219f694 - readable. matched: src/ov022/FUN_overlay_22__0219f694.c
/* Resolve a projectile generation handle to its live object pointer, or null. */
#define OV_SELF_0219F694
#include "psz_ov022.h"

void *BossMech_ProjMgrResolve(unsigned int *p,unsigned int handle)
{
    unsigned int *child;
    int index=(unsigned short)handle;
    if(index>=20)return 0;
    child=OV_PTR(unsigned int *, p[index]);
    if(!child)return 0;
    if(handle!=child[5])return 0;
    return child;
}
