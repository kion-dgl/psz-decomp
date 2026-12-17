// FUN_overlay_23__0219c6d4 - readable. matched: src/ov023/FUN_overlay_23__0219c6d4.c
/* Begin the Mother glide-combo attack track and set swing count. */
#define OV_SELF_0219C6D4
#include "psz_ov023.h"

void EnemyTower_MotherGlideStartSwing(int *p) {if(!p[12]){int *c=OV_PTR(int *, p[1]);StageEvent_StartTrack(c,0,6,4096,0);p[12]=1;if(**OV_PTR(signed char **, c[5])==57)p[10]=3;else p[10]=1;}}
