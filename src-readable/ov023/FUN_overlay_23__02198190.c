// FUN_overlay_23__02198190 - readable. matched: src/ov023/FUN_overlay_23__02198190.c
/* Construct the Rappy AI state host and allocate its 4 state objects. */
#define OV_SELF_02198190
#include "psz_ov023.h"

void *EnemyTower_RappyAiCtor(int *self){void *slot_ptr;StageStateHost_CtorA(self);self[0]=(OV_U32(g_EnemyTower_RappyAiVtable));self[12]=g_EnemyTower_ZeroFx;self[13]=-1;self[14]=-1;self[15]=0;self[16]=0;self[17]=0;self[18]=0;self[19]=0;self[20]=0;slot_ptr=psz_new(20);if(slot_ptr)slot_ptr=EnemyTower_RappyAmbushStateCtor(slot_ptr);self[17]=OV_S32(slot_ptr);slot_ptr=psz_new(36);if(slot_ptr)slot_ptr=EnemyTower_RappyFleeStateCtor(slot_ptr);self[18]=OV_S32(slot_ptr);slot_ptr=psz_new(12);if(slot_ptr)slot_ptr=EnemyTower_RappyFlinchStateCtor(slot_ptr);self[19]=OV_S32(slot_ptr);slot_ptr=psz_new(24);if(slot_ptr)slot_ptr=EnemyTower_RappyRoamStateCtor(slot_ptr);self[20]=OV_S32(slot_ptr);return self;}
