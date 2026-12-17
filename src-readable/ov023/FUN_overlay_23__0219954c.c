// FUN_overlay_23__0219954c - readable. matched: src/ov023/FUN_overlay_23__0219954c.c
/* Release the Booma claw-swipe attack collider slot if allocated. */
#define OV_SELF_0219954C
#include "psz_ov023.h"

void EnemyTower_BoomaSwipeExit(unsigned int *p) { if(p[4]!=~0U) { ColliderPool_ReleaseSlot(OV_VPTR(p[1]),p[4]); p[4]=~0U; } }
