// FUN_overlay_22__0219ef60 - readable. matched: src/ov022/FUN_overlay_22__0219ef60.c
/* Destroy the projectile manager, run base actor destructor, and free memory. */
#define OV_SELF_0219EF60
#include "psz_ov022.h"

void *BossMech_ActorDeletingDtor(unsigned int *p)
{
    p[0]=((unsigned int)g_BossMech_ActorVtable);
    BossMech_ProjMgrDestroy(p);
    BossMech_SetArenaCameraMode(3);
    StageActor_BaseDtorV5(p);
    psz_delete(p);
    return p;
}
