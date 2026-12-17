// FUN_overlay_23__02198754 - readable. matched: src/ov023/FUN_overlay_23__02198754.c
/* Disable Rappy hit detection and start the flee animation track. */
#define OV_SELF_02198754
#include "psz_ov023.h"

void EnemyTower_RappyFleeEnter(unsigned int *p) {void *actor_ref=OV_VPTR(p[1]);G9EnemyPart_SetHitFlag(actor_ref,0,0);StageEvent_StartTrack(actor_ref,0,6,4096,0);p[3]=0;}
