// FUN_overlay_22__0219f808 - readable. matched: src/ov022/FUN_overlay_22__0219f808.c
/* Initialize an orb projectile descriptor with default mode, zero vectors, and TTL 10. */
#define OV_SELF_0219F808
#include "psz_ov022.h"

int *BossMech_OrbProjDescInit(int *p)
{
    p[0]=2;
    p[1]=-1;
    vec3_set(p+2,0,0,0);
    vec3_set(p+5,0,0,0);
    p[8]=10;
    p[9]=0;
    return p;
}
