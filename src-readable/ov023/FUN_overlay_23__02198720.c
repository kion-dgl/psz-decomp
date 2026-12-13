// FUN_overlay_23__02198720 - readable. matched: src/ov023/FUN_overlay_23__02198720.c
/* Reveal the Rappy model and enable its hit and collision slots. */
#define OV_SELF_02198720
#include "psz_ov023.h"

void EnemyTower_RappyAmbushExit(void **p) {void *actor_ref=p[1];ModelPartList_SetPartVisible(actor_ref,0,1);G9EnemyPart_SetHitFlag(actor_ref,0,1);ColliderList_SetSlotActive(actor_ref,0,1);}
