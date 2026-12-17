// FUN_overlay_23__02198af4 - readable. matched: src/ov023/FUN_overlay_23__02198af4.c
/* Start the Rappy idle/peck track with a randomized duration. */
#define OV_SELF_02198AF4
#include "psz_ov023.h"

void EnemyTower_RappyRoamStartIdle(unsigned int *p) {StageEvent_StartTrack(OV_VPTR(p[1]),0,2,4096,0);p[4]=FieldRand_Mod(368640)+245760;p[3]=0;}
