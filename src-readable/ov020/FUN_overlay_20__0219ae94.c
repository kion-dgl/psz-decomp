// FUN_overlay_20__0219ae94 - readable. matched: src/ov020/FUN_overlay_20__0219ae94.c
/* Play the ground-to-air liftoff animation track and set sub-phase 0. */
#define OV_SELF_0219AE94
#include "psz_ov020.h"

void BossReyburn_TakeoffBeginLiftoff(unsigned int *p) {unsigned int *child=OV_PTR(unsigned int *, p[1]);child[59]&=~1;StageEvent_StartTrack(child,0,7,4096,10);p[5]=0;}
