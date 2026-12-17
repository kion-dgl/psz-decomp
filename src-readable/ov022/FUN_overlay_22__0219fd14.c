// FUN_overlay_22__0219fd14 - readable. matched: src/ov022/FUN_overlay_22__0219fd14.c
/* Copy a 36-byte bolt projectile descriptor including position and velocity vectors. */
#define OV_SELF_0219FD14
#include "psz_ov022.h"

void *BossMech_BoltProjDescCopy(unsigned int *p,const unsigned int *in)
{
    p[0]=in[0];
    p[1]=in[1];
    *(BossMechVec3 *)(p+2)=*(const BossMechVec3 *)(in+2);
    *(BossMechVec3 *)(p+5)=*(const BossMechVec3 *)(in+5);
    p[8]=in[8];
    return p;
}
