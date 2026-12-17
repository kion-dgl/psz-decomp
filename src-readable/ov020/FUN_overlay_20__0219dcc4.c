// FUN_overlay_20__0219dcc4 - readable. matched: src/ov020/FUN_overlay_20__0219dcc4.c
/* Start the roar animation track on entering the roar state. */
#define OV_SELF_0219DCC4
#include "psz_ov020.h"

void BossReyburn_RoarEnter(void **self) {
    StageEvent_StartTrack(self[1],0x0,0x1,0x1000,0xa);
}
