// FUN_overlay_23__021999a8 - readable. matched: src/ov023/FUN_overlay_23__021999a8.c
/* Start the Booma idle animation track and clear its elapsed timer. */
#define OV_SELF_021999A8
#include "psz_ov023.h"

void EnemyTower_BoomaIdleEnter(unsigned int *p) { StageEvent_StartTrack(OV_VPTR(p[1]),0,1,0x1000,0); p[3]=0; }
