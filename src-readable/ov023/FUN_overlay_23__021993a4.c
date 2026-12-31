// FUN_overlay_23__021993a4 - readable. matched: src/ov023/FUN_overlay_23__021993a4.c
/* Queue the default Booma state once the spawn animation finishes. */
#define OV_SELF_021993A4
#include "psz_ov023.h"

void EnemyTower_BoomaSpawnUpdate(void **self) {
    if(StageEvent_IsTrackEmpty(self[1],0)) StageStateMachine_QueueDefault(self[2]);
}
