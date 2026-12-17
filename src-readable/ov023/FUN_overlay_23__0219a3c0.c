// FUN_overlay_23__0219a3c0 - readable. matched: src/ov023/FUN_overlay_23__0219a3c0.c
/* Disable Mother hit detection and start the death animation track. */
#define OV_SELF_0219A3C0
#include "psz_ov023.h"

void EnemyTower_MotherDeathEnter(void **p) {void *actor_ref=p[1];G9EnemyPart_SetHitFlag(actor_ref,0,0);StageEvent_StartTrack(actor_ref,0,3,4096,0);}
