// FUN_overlay_23__0219ce4c - readable. matched: src/ov023/FUN_overlay_23__0219ce4c.c
/* Return to the default Mother state once the flinch track ends. */
#define OV_SELF_0219CE4C
#include "psz_ov023.h"

void EnemyTower_MotherFlinchUpdate(void **self) {
    if(StageEvent_IsTrackEmpty(self[1],0)) StageStateMachine_QueueDefault(self[2]);
}
