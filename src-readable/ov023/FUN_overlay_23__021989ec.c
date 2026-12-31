// FUN_overlay_23__021989ec - readable. matched: src/ov023/FUN_overlay_23__021989ec.c
/* Return to the default Rappy state once the flinch track ends. */
#define OV_SELF_021989EC
#include "psz_ov023.h"

void EnemyTower_RappyFlinchUpdate(void **self) {
    if(StageEvent_IsTrackEmpty(self[1],0)) StageStateMachine_QueueDefault(self[2]);
}
