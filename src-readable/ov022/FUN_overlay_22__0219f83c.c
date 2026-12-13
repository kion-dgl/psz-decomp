// FUN_overlay_22__0219f83c - readable. matched: src/ov022/FUN_overlay_22__0219f83c.c
/* Construct an orb boss projectile from its descriptor, clearing effect/collider handles. */
#define OV_SELF_0219F83C
#include "psz_ov022.h"

void *BossMech_OrbProjCtor(unsigned char *p,const unsigned char *descriptor)
{
    BossMech_ProjBaseCtor(p);
    *OV_PTR(unsigned int *, p)=((unsigned int)g_BossMech_OrbProjVtable);
    BossMech_OrbProjDescInit(p+24);
    *(int *)(p+64)=-1;
    *(int *)(p+68)=-1;
    *(int *)(p+72)=-1;
    *(int *)(p+76)=-1;
    *(int *)(p+80)=0;
    *(int *)(p+84)=0;
    *(int *)(p+88)=0;
    BossMech_OrbProjDescCopy(p+24,descriptor);
    *(BossMechVec3 *)(p+8)=*(const BossMechVec3 *)(descriptor+8);
    return p;
}
