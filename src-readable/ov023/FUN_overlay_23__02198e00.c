// FUN_overlay_23__02198e00 - readable. matched: src/ov023/FUN_overlay_23__02198e00.c
/* Allocate and construct a Booma/Gigobooma actor with its vtable. */
#define OV_SELF_02198E00
#include "psz_ov023.h"

void *EnemyTower_BoomaCreate(unsigned int a,unsigned int b) { unsigned int *p=psz_new(212); if(p) { EnemyActor_Ctor(p,a,b); p[0]=(OV_U32(g_EnemyTower_BoomaActorVtable)); } return p; }
