// FUN_overlay_22__0219f700 - readable. matched: src/ov022/FUN_overlay_22__0219f700.c
/* Construct the base boss projectile and register it with the projectile manager. */
#define OV_SELF_0219F700
#include "psz_ov022.h"

int *BossMech_ProjBaseCtor(int *p)
{
    void *m;
    p[0]=((unsigned int)g_BossMech_ProjBaseVtable);
    p[1]=0;
    vec3_set(p+2,0,0,0);
    p[5]=-1;
    m=g_BossMech_ProjMgrSingleton;
    if(m)p[5]=BossMech_ProjMgrRegister(m,p);
    return p;
}
