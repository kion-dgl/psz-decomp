// FUN_overlay_20__0219b1d4 - readable. matched: src/ov020/FUN_overlay_20__0219b1d4.c
/* Start the ground standing idle animation track. */
#define OV_SELF_0219B1D4
#include "psz_ov020.h"

void BossReyburn_StandIdleEnter(void **self) { StageEvent_StartTrack(self[1],0,4,0x1000,0); }
