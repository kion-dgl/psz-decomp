// FUN_overlay_23__021999c4 - readable. matched: src/ov023/FUN_overlay_23__021999c4.c
/* Advance the Booma idle timer and return to default when track ends. */
#define OV_SELF_021999C4
#include "psz_ov023.h"

void EnemyTower_BoomaIdleUpdate(unsigned int *p) {if(StageEvent_IsTrackEmpty(OV_VPTR(p[1]),0))StageStateMachine_QueueDefault(OV_VPTR(p[2]));p[3]+=G8EnemyActor_GetSpeed(OV_VPTR(p[1]));}
