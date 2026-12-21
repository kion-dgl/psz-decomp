// FUN_overlay_20__0219dcd8 - readable. matched: src/ov020/FUN_overlay_20__0219dcd8.c
/* Finish the roar state once the roar animation track completes. */
#define OV_SELF_0219DCD8
#include "psz_ov020.h"

void BossReyburn_RoarUpdate(void **self) {
    if(StageEvent_IsTrackEmpty(self[1],0)) StageStateMachine_QueueDefault(self[2]);
}
