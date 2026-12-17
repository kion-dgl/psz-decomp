// FUN_overlay_22__0219fc94 - readable. matched: src/ov022/FUN_overlay_22__0219fc94.c
/* Initialize a bolt projectile descriptor with default mode and zero vectors. */
#define OV_SELF_0219FC94
#include "psz_ov022.h"

int *BossMech_BoltProjDescInit(int *p)
{
    p[0]=2;
    p[1]=-1;
    vec3_set(p+2,0,0,0);
    vec3_set(p+5,0,0,0);
    p[8]=0;
    return p;
}
