// FUN_overlay_21__0219e308 - readable. matched: src/ov021/FUN_overlay_21__0219e308.c
/* Bind and advance the charge sweep model animation slots before returning to idle. */
#define OV_SELF_0219E308
#include "psz_ov021.h"

void BossOctoDiablo_State12ChargeSweepUpdate(int *self) { void *owner=OV_VPTR(self[1]);int *state=OV_PTR(int *, self[2]);if(BossOctoDiablo_AreTentaclesReadyExcept(owner,3)){if((OV_PTR(unsigned int *, self))[6]%15u==0 && self[5]<3){if(self[4]==0){StageActorTable_BindSlotAnim(owner,0,4,0,4096);StageActor_SetModelSlot(owner,0,4,0);}else{StageActor_ResetModelAnim(owner,0,4);self[5]++;}self[4]=self[4]==0?1:0;}(OV_PTR(unsigned int *, self))[6]++;}if(BossOctoDiablo_AreTentaclesReadyExcept(owner,0)){state[32]=1;StageStateMachine_QueueDefault(state);} }
