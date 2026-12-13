// FUN_overlay_23__0219a3e4 - readable. matched: src/ov023/FUN_overlay_23__0219a3e4.c
/* Hide Mother once death finishes and flag completion when idle. */
#define OV_SELF_0219A3E4
#include "psz_ov023.h"

void EnemyTower_MotherDeathUpdate(int **p) {int *actor_obj=p[1],done=0,inactive;if(StageEvent_IsTrackEmpty(actor_obj,0)){ModelPartList_SetPartVisible(actor_obj,0,0);StageActor_LockFxBit(actor_obj,1);done=1;}inactive=HandleTable_IsEmpty(actor_obj);if(done&&inactive)actor_obj[37]|=0x10000;}
