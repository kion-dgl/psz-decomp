// FUN_overlay_23__0219933c - readable. matched: src/ov023/FUN_overlay_23__0219933c.c
/* Query the world position of the Booma AI target handle if valid. */
#define OV_SELF_0219933C
#include "psz_ov023.h"

int EnemyTower_BoomaAiGetTargetPos(unsigned int *p,void *out) { unsigned int h=p[20]; if(h!=~0U)return G10_ActorGetWorldPos(h,out); return 0; }
