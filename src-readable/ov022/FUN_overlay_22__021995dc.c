// FUN_overlay_22__021995dc - readable. matched: src/ov022/FUN_overlay_22__021995dc.c
/* Track target yaw and execute the Humilias left-arm sweep attack sequence. */
#define OV_SELF_021995DC
#include "psz_ov022.h"

void BossMech_CoreStateSweepLUpdate(char *self)
{
    int stage=BossMech_SubGetAnimId(self);
    unsigned old;
    signed char packet[8];
    switch(stage) {
        case 21:
        old=*OV_PTR(unsigned short *, (self+42));
        *OV_PTR(unsigned short *, (self+42))=BossMech_CoreStepYawToPlayer(self,*OV_PTR(signed char *, (self+ 333)));
        if(BossMech_SubIsAnimEnding(self)) {
            *OV_PTR(unsigned short *, (self+ 314))=BossMech_AngleDelta(old,*OV_PTR(unsigned short *, (self+42)));
            BossMech_CoreSyncRootAndAnim(self,22);
        }
        break;
        case 22:
        *OV_PTR(unsigned short *, (self+42))+=*OV_PTR(unsigned short *, (self+ 314));
        if(BossMech_SubIsAnimFrame(self,8192)==1)BossMech_CoreFireOrbBarrage(self,3,9);
        if(BossMech_SubIsAnimEnding(self)) {
            if(*OV_PTR(signed char *, (self+ 336))>0) {
                --*OV_PTR(signed char *, (self+ 336));
                BossMech_CoreSyncRootAndAnim(self,22);
            } else
            BossMech_CoreSyncRootAndAnim(self,23);
        }
        break;
        case 23:
        break;
    }
    BossMech_SubSetTransform(self,self+16,*OV_PTR(unsigned short *, (self+40)),*OV_PTR(unsigned short *, (self+42)),*OV_PTR(unsigned short *, (self+44)));
    switch(stage) {
        case 21:
        case 22:
        break;
        case 23:
        if(BossMech_SubIsAnimEnding(self)) {
            if(*OV_PTR(signed char *, (self+ 337)) && *OV_PTR(signed char *, (self+ 337))==8) {
                BossMech_CoreCopyCmd8(packet,OV_PTR(signed char *, (self+ 332)));
                packet[0]=*OV_PTR(signed char *, (self+ 337));
                packet[4]=*OV_PTR(signed char *, (self+ 338));
                packet[5]=0;
                packet[6]=0;
                BossMech_CoreSetState(self,8,packet);
            }
        }
        break;
        default:
        BossMech_CoreDecideAfterSweep(self);
        break;
    }
}
