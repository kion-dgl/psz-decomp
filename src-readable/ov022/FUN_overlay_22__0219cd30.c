// FUN_overlay_22__0219cd30 - readable. matched: src/ov022/FUN_overlay_22__0219cd30.c
/* Animate Chaos's 2 expanding hazard rings and apply player damage checks. */
#define OV_SELF_0219CD30
#include "psz_ov022.h"

void BossMech_ChaosUpdateRingSlots(char *self)
{
    int i=0;
    char *base=self+ 116;
    for(;i<2;i++) {
        char *slot=base+i*20;
        int t=*(int *)slot;
        if(t==0)
            BossMech_ChaosClearRingSlot(self,i); else
        {
            int scale=0x1000;
            BossMechVec3 v;
            int r;
            if(t<=150&&t>=113) {
                if(t<=150&&t>=144)scale=((150-t)*0x666)/6;
                else if(t<=119&&t>=113)scale=((119-t)*0xc00)/6+ 1638;
                else scale=0x666;
            }
            if(t<=6&&t>=0) {
                unsigned bits;
                if(t>0)bits=SoftFloat_Mul(0x3f000000,SoftFloat_FromInt(t<<12));
                else bits=SoftFloat_Div(SoftFloat_FromInt(t<<12),0x3f000000);
                scale=SoftFloat_ToInt(bits)/6;
            }
            v.x=scale;
            v.y=0x1000;
            v.z=scale;
            BossMech_SubSetEffectScale(self,*(int *)(slot+4),&v);
            r=(int)(((long long)scale*0x3800+ 2048)>>12);
            r=(int)(((long long)r*r+ 2048)>>12);
            BossMech_ChaosHitPlayersInRing(self,*(int *)(slot+8),*(int *)(slot+ 16),r);
            if(*(int *)slot>0)(*(int *)slot)--;
        }
    }
}
