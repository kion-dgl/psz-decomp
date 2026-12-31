// FUN_overlay_23__021993dc - readable. matched: src/ov023/FUN_overlay_23__021993dc.c
/* Start the Booma claw-swipe track and reset its attack collider. */
#define OV_SELF_021993DC
#include "psz_ov023.h"

void EnemyTower_BoomaSwipeEnter(unsigned int *p) {StageEvent_StartTrack(OV_VPTR(p[1]),0,6,4096,0);p[3]=0;p[4]=-1u;p[5]=0;}
