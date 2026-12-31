// FUN_overlay_20__0219aa1c - readable. matched: src/ov020/FUN_overlay_20__0219aa1c.c
/* Finish the stagger state once its animation track completes. */
#define OV_SELF_0219AA1C
#include "psz_ov020.h"

void BossReyburn_StaggerUpdate(void **self) {
    if(StageEvent_IsTrackEmpty(self[1],0)) StageStateMachine_QueueDefault(self[2]);
}
