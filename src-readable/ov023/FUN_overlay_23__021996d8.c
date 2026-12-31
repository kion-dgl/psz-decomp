// FUN_overlay_23__021996d8 - readable. matched: src/ov023/FUN_overlay_23__021996d8.c
/* Return to the default Booma state once the flinch track ends. */
#define OV_SELF_021996D8
#include "psz_ov023.h"

void EnemyTower_BoomaFlinchUpdate(void **self) {
    if(StageEvent_IsTrackEmpty(self[1],0)) StageStateMachine_QueueDefault(self[2]);
}
