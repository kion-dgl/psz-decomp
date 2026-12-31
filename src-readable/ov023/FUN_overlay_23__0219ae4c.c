// FUN_overlay_23__0219ae4c - readable. matched: src/ov023/FUN_overlay_23__0219ae4c.c
/* Restore Mother visibility, hit detection, and active state flag. */
#define OV_SELF_0219AE4C
#include "psz_ov023.h"

void EnemyTower_MotherWarpExit(void **p) { void *owner_actor=p[1]; ModelPartList_SetPartVisible(owner_actor,0,1); G9EnemyPart_SetHitFlag(owner_actor,0,1); StageActor_SetStateFlagBit3(owner_actor); }
