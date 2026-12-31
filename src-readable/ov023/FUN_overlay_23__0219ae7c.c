// FUN_overlay_23__0219ae7c - readable. matched: src/ov023/FUN_overlay_23__0219ae7c.c
/* Start the Mother spiral-spin track and load repeat count. */
#define OV_SELF_0219AE7C
#include "psz_ov023.h"

void EnemyTower_MotherSpinEnter(unsigned int *p) {signed char *parent=OV_PTR(signed char *, p[2])+144;StageEvent_StartTrack(OV_VPTR(p[1]),0,9,4096,0);p[3]=0;p[4]=parent[21];}
