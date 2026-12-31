// FUN_overlay_20__0219e604 - readable. matched: src/ov020/FUN_overlay_20__0219e604.c
/* Finish the flinch state once the flinch animation track completes. */
#define OV_SELF_0219E604
#include "psz_ov020.h"

void BossReyburn_FlinchUpdate(void **self) {
    if(StageEvent_IsTrackEmpty(self[1],0)) StageStateMachine_QueueDefault(self[2]);
}
