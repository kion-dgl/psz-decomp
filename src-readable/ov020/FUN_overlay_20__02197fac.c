// FUN_overlay_20__02197fac - readable. matched: src/ov020/FUN_overlay_20__02197fac.c
/* Construct BossReyburn actor (enemy ID 61) and initialize all five combat sub-controllers. */
#define OV_SELF_02197FAC
#include "psz_ov020.h"

void * BossReyburn_ActorCtor(int *self,int identifier) { EnemyActor_Ctor(self,identifier,61);self[0]=((unsigned int)g_BossReyburn_ActorVtable);self[53]=0;self[54]=0;self[55]=0;self[56]=0;self[57]=0;self[58]=g_BossReyburn_ZeroFx;self[59]=768;self[45]=8;BossReyburn_FlightCtrlAlloc(self);BossReyburn_FireballPoolAlloc(self);BossReyburn_FlamePillarPoolAlloc(self);BossReyburn_MeteorCtrlAlloc(self);BossReyburn_ShockwaveCtrlAlloc(self);return self; }
