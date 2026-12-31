// FUN_overlay_23__02198b50 - readable. matched: src/ov023/FUN_overlay_23__02198b50.c
/* Start the Rappy walk track with a randomized wander duration. */
#define OV_SELF_02198B50
#include "psz_ov023.h"

void EnemyTower_RappyRoamStartWalk(unsigned int *p) {StageEvent_StartTrack(OV_VPTR(p[1]),0,3,4096,0);p[4]=FieldRand_Mod(368640)+368640;p[3]=1;}
