// FUN_overlay_23__02199a2c - readable. matched: src/ov023/FUN_overlay_23__02199a2c.c
/* Construct a Mother actor, set its vtable, and init its orb pool. */
#define OV_SELF_02199A2C
#include "psz_ov023.h"

void *EnemyTower_MotherCtor(unsigned char *p,int id,int kind) {EnemyActor_Ctor(p,id,kind);*OV_PTR(unsigned int *, p)=(OV_U32(g_EnemyTower_MotherActorVtable));OV_U16_AT(p, 212)=0;OV_S32_AT(p, 216)=0;OV_S32_AT(p, 220)=0;OV_S32_AT(p, 224)=0;OV_S32_AT(p, 228)=-1;OV_S32_AT(p, 180)=8;EnemyTower_MotherOrbPoolInit(p);return p;}
