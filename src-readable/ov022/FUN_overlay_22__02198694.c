// FUN_overlay_22__02198694 - readable. matched: src/ov022/FUN_overlay_22__02198694.c
/* Activate an idle 3x3 floor-grid slot with the given hazard mode and delay. */
#define OV_SELF_02198694
#include "psz_ov022.h"

int BossMech_CoreArmGridSlot(char *p,int index,int value,int extra)
{
    if(index>=0 && index<9) {
        int *slot=(int *)(p+92+index*24);
        if(!slot[0]) {
            BossMech_GridSlotInit(slot);
            ((char *)slot)[20]=0;
            ((char *)slot)[21]=0;
            slot[0]=value;
            slot[2]=extra;
            return 1;
        }
    }
    return 0;
}
