// FUN_overlay_23__02198da8 - readable. matched: src/ov023/FUN_overlay_23__02198da8.c
/* Start the Rappy alert hop animation track and cooldown timer. */
#define OV_SELF_02198DA8
#include "psz_ov023.h"

void EnemyTower_RappyRoamStartAlert(unsigned int *p) {StageEvent_StartTrack(OV_VPTR(p[1]),0,4,4096,0);p[3]=2;p[5]=FieldRand_Mod(245760)+122880;}
