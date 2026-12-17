// FUN_overlay_22__0219ef40 - readable. matched: src/ov022/FUN_overlay_22__0219ef40.c
/* Destroy the projectile manager, restore camera mode, and run base actor dtor. */
#define OV_SELF_0219EF40
#include "psz_ov022.h"

void *BossMech_ActorDtor(unsigned int *p)
{
    p[0]=((unsigned int)g_BossMech_ActorVtable);
    BossMech_ProjMgrDestroy(p);
    BossMech_SetArenaCameraMode(3);
    StageActor_BaseDtorV5(p);
    return p;
}
