// FUN_overlay_22__02199048 - readable. matched: src/ov022/FUN_overlay_22__02199048.c
/* Enter the Humilias combine state at the saved split anchor and begin standup. */
#define OV_SELF_02199048
#include "psz_ov022.h"

void BossMech_CoreStateCombineEnter(int *self)
{
    self[80]=0;
    *(BossMechVec3 *)(self+7)=g_ZeroVec3Const;
    *(BossMechVec3 *)(self+4)=g_ZeroVec3Const;
    (OV_PTR(unsigned short *, self))[20]=0;
    (OV_PTR(unsigned short *, self))[21]=0;
    (OV_PTR(unsigned short *, self))[22]=0;
    BossMech_CtrlGetAnchor(OV_VPTR(self[2]),self+4,self+6,OV_OFF_PTR(self, 0x2a));
    BossMech_SubSetTransform(self,self+4,(OV_PTR(unsigned short *, self))[20],(OV_PTR(unsigned short *, self))[21],(OV_PTR(unsigned short *, self))[22]);
    BossMech_SubSetVisible(self,1);
    BossMech_CoreSetPartHitMask(self,1,1);
    if((OV_PTR(signed char *, self))[0x136]==0)BossMech_SubPlayAnim(self,16);
    else BossMech_SubPlayAnim(self,19);
}
