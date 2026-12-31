// FUN_overlay_23__0219838c - readable. matched: src/ov023/FUN_overlay_23__0219838c.c
/* Query the world position of the Rappy AI current target handle. */
#define OV_SELF_0219838C
#include "psz_ov023.h"

typedef int (*Position)(int,void *);

int EnemyTower_RappyAiGetTargetPos(int *self,void *output) { return ((Position)(OV_U32(g_EnemyTower_GetActorPosThumb) + 0u))(self[13],output); }
