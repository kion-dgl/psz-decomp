// FUN_overlay_22__0219f628 - readable. matched: src/ov022/FUN_overlay_22__0219f628.c
/* Register a projectile in the first free slot (0..19) and return a generation handle. */
#define OV_SELF_0219F628
#include "psz_ov022.h"

unsigned int BossMech_ProjMgrRegister(unsigned int *p,void *child)
{
    int i;
    if(!child)return ~0U;
    for(i=0;i<20;i++) {
        if(!p[i]) {
            unsigned int handle;
            p[i]=(unsigned int)child;
            handle=(p[20]<<16)+i;
            p[20]++;
            return handle;
        }
    }
    return ~0U;
}
