// FUN_overlay_22__0219f65c - readable. matched: src/ov022/FUN_overlay_22__0219f65c.c
/* Clear a projectile manager slot if its stored handle matches. */
#define OV_SELF_0219F65C
#include "psz_ov022.h"

void BossMech_ProjMgrUnregister(unsigned int **slots,unsigned int handle)
{
    int index=(unsigned short)handle;
    if(index<20 && slots[index] && slots[index][5]==handle)slots[index]=0;
}
