// FUN_overlay_22__02199bc0 - readable. matched: src/ov022/FUN_overlay_22__02199bc0.c
/* On the host, select a close-range follow-up state or return to idle after a rush. */
#define OV_SELF_02199BC0
#include "psz_ov022.h"

void BossMech_CoreDecideAfterRush(int *self) {
    signed char command[8];
    if(BossMech_IsLocalHost()==1){
        BossMech_CoreCmdInit(command);
        if(BossMech_FindNearestPlayer(self,0x40000)!=-1){
            if(FieldRand_Mod(2)==0){command[0]=10;command[1]=-1;}
            else{command[0]=11;command[1]=-1;}
        }else{{int tgt=BossMech_FindLowestHpPlayer();command[0]=4;command[1]=tgt;}}
        BossMech_ActorSendCoreCmd(OV_VPTR(self[1]),command);
    }
}
