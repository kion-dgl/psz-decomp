// FUN_overlay_21__0219ecfc - readable. matched: src/ov021/FUN_overlay_21__0219ecfc.c
/* Wait for the roar animation track to end before queueing the default AI state. */
#define OV_SELF_0219ECFC
#include "psz_ov021.h"

void BossOctoDiablo_State18RoarTauntUpdate(void **self) {
    if(StageEvent_IsTrackEmpty(self[1],0)) StageStateMachine_QueueDefault(self[2]);
}
