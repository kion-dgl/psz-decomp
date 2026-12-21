// FUN_overlay_22__0219aa30 - readable. matched: src/ov022/FUN_overlay_22__0219aa30.c
/* Apply and cache world position and Euler angles on this sub-actor's model slot. */
#define OV_SELF_0219AA30
#include "psz_ov022.h"

void BossMech_SubSetTransform(unsigned char *p,const BossMechVec3 *position,unsigned short x,unsigned short y,unsigned short z)
{
    ModelPartList_SetPartTransform(*OV_PTR(void **, (p+4)),**(int **)(p+12),position,x,y,z);
    *(BossMechVec3 *)(p+16)=*position;
    *OV_PTR(unsigned short *, (p+40))=x;
    *OV_PTR(unsigned short *, (p+42))=y;
    *OV_PTR(unsigned short *, (p+44))=z;
}
