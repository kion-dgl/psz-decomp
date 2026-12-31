// FUN_overlay_23__0219a364 - readable. matched: src/ov023/FUN_overlay_23__0219a364.c
/* Query the world position of the Mother AI target handle. */
#define OV_SELF_0219A364
#include "psz_ov023.h"

typedef int (*Position)(int,void *);

int EnemyTower_MotherAiGetTargetPos(int *self,void *output) { return ((Position)(OV_U32(g_EnemyTower_GetActorPosThumb) + 0u))(self[25],output); }
