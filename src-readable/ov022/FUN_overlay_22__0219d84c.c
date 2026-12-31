// FUN_overlay_22__0219d84c - readable. matched: src/ov022/FUN_overlay_22__0219d84c.c
/* Orbit Chaos around the anchor point while periodically firing bolts. */
#define OV_SELF_0219D84C
#include "psz_ov022.h"

void BossMech_ChaosStateOrbitUpdate(int *self)
{
    BossMechOrbitFrame f;
    short *table=g_SinCosTableRaw;
    f.x=0;
    f.z=0;
    f.angle=0;
    BossMech_CtrlGetAnchor(OV_VPTR(self[2]),&f.x,&f.z,&f.angle);
    (OV_PTR(unsigned short *, self))[21]=((int)(0u-((unsigned)self[18]<<16)))/150+f.angle;
    self[4]=f.x+(int)(((long long)table[((OV_PTR(unsigned short *, self))[21]>>4)*2+1]*8192+2048)>>12);
    self[6]=f.z-(int)(((long long)table[((OV_PTR(unsigned short *, self))[21]>>4)*2]*8192+2048)>>12);
    BossMech_SubSetTransform(self,self+4,(OV_PTR(unsigned short *, self))[20],(OV_PTR(unsigned short *, self))[21],(OV_PTR(unsigned short *, self))[22]);
    if(self[18]%22==0)BossMech_SubEmitBoltFromJoint(self,5,3);
    if(self[18]>=150)BossMech_ChaosSetState(self,10,0);
}
