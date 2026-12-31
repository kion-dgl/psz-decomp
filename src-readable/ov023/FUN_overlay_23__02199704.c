// FUN_overlay_23__02199704 - readable. matched: src/ov023/FUN_overlay_23__02199704.c
/* Disable Booma hit detection and start the death animation track. */
#define OV_SELF_02199704
#include "psz_ov023.h"

void EnemyTower_BoomaDeathEnter(unsigned int *p) {void *actor_ref=OV_VPTR(p[1]);G9EnemyPart_SetHitFlag(actor_ref,0,0);StageEvent_StartTrack(actor_ref,0,5,4096,0);p[3]=0;}
