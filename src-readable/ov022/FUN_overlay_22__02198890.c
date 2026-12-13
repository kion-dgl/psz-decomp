// FUN_overlay_22__02198890 - readable. matched: src/ov022/FUN_overlay_22__02198890.c
/* Build 9-cell trap update codes and either chain-detonate or arm stepped-on tiles. */
#define OV_SELF_02198890
#include "psz_ov022.h"

void BossMech_CoreEvalGridTrigger(unsigned char *self,signed char *marked)
{
    signed char states[9];
    int i;
    if(*OV_PTR(signed char *, (self+308))!=1)return;
    for(i=0;i<9;i++)states[i]=0;
    for(i=0;i<9;i++) {
        if(BOSSMECH_S32_IDX(self, 92, 24 * i)==2)states[i]=5;
        else if(marked[i])states[i]=4;
    }
    if(*(int *)(self+320)>=150) {
        for(i=0;i<9;i++)if(states[i])states[i]=3;
        BossMech_CoreDetonateGridCells(self,states);
    } else
    BossMech_CoreArmSteppedCells(self,states);
}
