// FUN_overlay_23__02199a98 - readable. matched: src/ov023/FUN_overlay_23__02199a98.c
/* Destroy and deallocate a Mother actor instance. */
#define OV_SELF_02199A98
#include "psz_ov023.h"

void *EnemyTower_MotherDeletingDtor(unsigned int *p) {p[0]=(OV_U32(g_EnemyTower_MotherActorVtable));ActorFx_ReleaseSlot(OV_VPTR(p[56]));EnemyTower_MotherOrbPoolCleanup(p);StageActor_BaseDtorV5(p);psz_delete(p);return p;}
