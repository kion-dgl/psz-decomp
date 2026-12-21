// FUN_overlay_22__021a0318 - readable. matched: src/ov022/FUN_overlay_22__021a0318.c
/* Bind the boss enemy actor to the controller and create Core, Mobius, and Chaos. */
#define OV_SELF_021A0318
#include "psz_ov022.h"

void BossMech_CtrlBindOwner(int *self,void *parent)
{
    StageStateCtrl_BindOwner(self,parent);
    if(parent) {
        if(parent) {
            self[12]=(int)BossMech_CoreCreate(parent,self);
            self[13]=(int)BossMech_MobiusCreate(parent,self);
            self[14]=(int)BossMech_ChaosCreate(parent,self);
        }
    }
}
