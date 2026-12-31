// FUN_overlay_22__0219f888 - readable. matched: src/ov022/FUN_overlay_22__0219f888.c
/* Copy a 40-byte orb projectile descriptor including position and velocity vectors. */
#define OV_SELF_0219F888
#include "psz_ov022.h"

void *BossMech_OrbProjDescCopy(unsigned int *p,const unsigned int *in)
{
    p[0]=in[0];
    p[1]=in[1];
    *(BossMechVec3 *)(p+2)=*(const BossMechVec3 *)(in+2);
    *(BossMechVec3 *)(p+5)=*(const BossMechVec3 *)(in+5);
    p[8]=in[8];
    p[9]=in[9];
    return p;
}
