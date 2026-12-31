// FUN_overlay_20__02198020 - readable. matched: src/ov020/FUN_overlay_20__02198020.c
/* Destroy BossReyburn sub-controllers in order and invoke base stage actor destructor. */
#define OV_SELF_02198020
#include "psz_ov020.h"

void *BossReyburn_ActorDtor(int *self) { self[0]=((unsigned int)g_BossReyburn_ActorVtable);BossReyburn_FlightCtrlFree(self);BossReyburn_FireballPoolFree(self);BossReyburn_FlamePillarPoolFree(self);BossReyburn_MeteorCtrlFree(self);BossReyburn_ShockwaveCtrlFree(self);StageActor_BaseDtorV5(self);return self; }
