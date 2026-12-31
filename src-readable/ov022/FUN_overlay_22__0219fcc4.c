// FUN_overlay_22__0219fcc4 - readable. matched: src/ov022/FUN_overlay_22__0219fcc4.c
/* Construct a bolt boss projectile from its descriptor, clearing handles and timers. */
#define OV_SELF_0219FCC4
#include "psz_ov022.h"

void *BossMech_BoltProjCtor(unsigned char *p,const unsigned char *descriptor)
{
    BossMech_ProjBaseCtor(p);
    *OV_PTR(unsigned int *, p)=((unsigned int)g_BossMech_BoltProjVtable);
    BossMech_BoltProjDescInit(p+24);
    *(int *)(p+60)=-1;
    *(int *)(p+64)=-1;
    *(int *)(p+68)=-1;
    *(int *)(p+72)=-1;
    *(int *)(p+76)=0;
    *(int *)(p+80)=0;
    *(int *)(p+84)=0;
    *(int *)(p+88)=0;
    *(int *)(p+92)=0;
    BossMech_BoltProjDescCopy(p+24,descriptor);
    *(BossMechVec3 *)(p+8)=*(const BossMechVec3 *)(descriptor+8);
    return p;
}
