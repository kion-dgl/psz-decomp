// FUN_overlay_23__0219b764 - readable. matched: src/ov023/FUN_overlay_23__0219b764.c
/* Start the Mother hover-chase track if not already playing. */
#define OV_SELF_0219B764
#include "psz_ov023.h"

void EnemyTower_MotherHoverEnter(void **p) {void *actor_ref=p[1];if(StageEventCtrl_GetTrackId(actor_ref,0)!=1)StageEvent_StartTrack(actor_ref,0,1,4096,0);}
