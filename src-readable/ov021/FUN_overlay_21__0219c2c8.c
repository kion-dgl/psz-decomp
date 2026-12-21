// FUN_overlay_21__0219c2c8 - readable. matched: src/ov021/FUN_overlay_21__0219c2c8.c
/* Clear sweep hit flags and release any active sweep collider handle. */
#define OV_SELF_0219C2C8
#include "psz_ov021.h"

void BossOctoDiablo_TentState04SweepExit(int *p) {void *c=OV_VPTR(p[1]);int *parent=OV_PTR(int *, p[2]);if(p[6]!=-1){ColliderPool_ReleaseSlot(c,p[6]);p[6]=-1;}G9EnemyPart_SetHitFlag(c,parent[11],1);G9EnemyPart_SetHitFlag(c,parent[12],1);}
