// FUN_overlay_23__02199a70 - readable. matched: src/ov023/FUN_overlay_23__02199a70.c
/* Release Mother actor effects, orb pool, and base stage-actor state. */
#define OV_SELF_02199A70
#include "psz_ov023.h"

void *EnemyTower_MotherDtor(unsigned int *p) {p[0]=(OV_U32(g_EnemyTower_MotherActorVtable));ActorFx_ReleaseSlot(OV_VPTR(p[56]));EnemyTower_MotherOrbPoolCleanup(p);StageActor_BaseDtorV5(p);return p;}
