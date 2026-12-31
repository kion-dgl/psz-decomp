// FUN_overlay_22__0219ef00 - readable. matched: src/ov022/FUN_overlay_22__0219ef00.c
/* Construct the BossMech enemy actor, locking party actors and setting camera mode. */
#define OV_SELF_0219EF00
#include "psz_ov022.h"

void * BossMech_ActorCtor(int *self,unsigned int owner,int kind)
{
    int mode;
    EnemyActor_Ctor(self,owner,kind);
    self[0]=((unsigned int)g_BossMech_ActorVtable);
    EnemyPoolMgr_LockPartyActors(g_EnemyPoolMgr);
    self[45]=60;
    mode=3;
    if(kind!=63 && kind==65)mode=4;
    BossMech_SetArenaCameraMode(mode);
    BossMech_ProjMgrCreate(self);
    return self;
}
