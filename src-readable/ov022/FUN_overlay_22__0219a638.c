// FUN_overlay_22__0219a638 - readable. matched: src/ov022/FUN_overlay_22__0219a638.c
/* Look up an active party player actor by slot index (0..3), optionally excluding dead. */
#define OV_SELF_0219A638
#include "psz_ov022.h"

void *BossMech_FindActivePlayer(int index,int filter)
{
    void *p;
    if(index>=0&&index<4) {
        p=FieldActorMgr_FindSlot(g_FieldActorMgr,index);
        if(p) {
            p=ActorReg_GetPlayer(p);
            if(p&&PlayerActor_IsActive(p)==1&&(!filter||!BattlePartyActor_IsDead(p)))return p;
        }
    }
    return 0;
}
