// FUN_overlay_23__0219aea0 - readable. matched: src/ov023/FUN_overlay_23__0219aea0.c
/* Advance Mother spiral-spin phases, aim steering, and track loops. */
#define OV_SELF_0219AEA0
#include "psz_ov023.h"

void EnemyTower_MotherSpinUpdate(int *self) { int *ai_host=OV_PTR(int *, self[2]);signed char *settings=OV_PTR(signed char *, ai_host)+144;void *owner=OV_VPTR(self[1]);switch(self[3]){case 0:if(StageEvent_IsTrackEmpty(owner,0)){StageEvent_StartTrack(owner,0,10,4096,0);self[3]=1;EnemyTower_MotherSpinAimTarget(self);}break;case 1:if(StageEvent_IsTrackEmpty(owner,0)){self[4]--;if(self[4]>0){StageEvent_StartTrack(owner,0,10,4096,0);EnemyTower_MotherSpinAimTarget(self);}else{StageEvent_StartTrack(owner,0,11,4096,0);self[3]=2;}}else EnemyTower_MotherSpinStepMove(self);break;case 2:if(StageEvent_IsTrackEmpty(owner,0))StageStateMachine_QueueDefault(ai_host);break;}if(StageEvent_TestTrackBit(owner,0,4)){StageEvent_ClearTrackBit(owner,0,4);EnemyTower_MotherSpawnAttack(owner,settings[20]);} }
