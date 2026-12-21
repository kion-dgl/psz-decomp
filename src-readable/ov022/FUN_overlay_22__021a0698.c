// FUN_overlay_22__021a0698 - readable. matched: src/ov022/FUN_overlay_22__021a0698.c
/* Apply a synchronized split/combine anchor and dispatch commands to the units. */
#define OV_SELF_021A0698
#include "psz_ov022.h"

void BossMech_CtrlApplySplitAnchor(int *self,signed char *position,void *first,void *second)
{
    if(self[2]==self[28]) {
        self[21]=position[0]*4096;
        self[22]=position[1]*4096;
        *OV_PTR(unsigned short *, (self+23))=(unsigned char)position[2]<<8;
        if(self[13])BossMech_MobiusApplyStatePacket(OV_VPTR(self[13]),first);
        if(self[14])BossMech_ChaosApplyStatePacket(OV_VPTR(self[14]),second);
    } else
    if(self[2]==self[27])BossMech_CtrlRequestSplit(self);
}
