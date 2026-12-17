// FUN_overlay_20__02198054 - readable. matched: src/ov020/FUN_overlay_20__02198054.c
/* Destroy BossReyburn sub-controllers, base actor, and free the actor allocation. */
#define OV_SELF_02198054
#include "psz_ov020.h"

void *BossReyburn_ActorDeletingDtor(int *self) { self[0]=((unsigned int)g_BossReyburn_ActorVtable);BossReyburn_FlightCtrlFree(self);BossReyburn_FireballPoolFree(self);BossReyburn_FlamePillarPoolFree(self);BossReyburn_MeteorCtrlFree(self);BossReyburn_ShockwaveCtrlFree(self);StageActor_BaseDtorV5(self);psz_delete(self);return self; }
