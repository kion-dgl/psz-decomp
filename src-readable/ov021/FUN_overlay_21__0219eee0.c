// FUN_overlay_21__0219eee0 - readable. matched: src/ov021/FUN_overlay_21__0219eee0.c
/* Wait for host readiness and network sync before transitioning from Wait state. */
#define OV_SELF_0219EEE0
#include "psz_ov021.h"

void BossOctoDiablo_State03WaitUpdate(char *self){char *owner=OV_PTR_AT(char *, self, 4),*state=OV_PTR_AT(char *, self, 8);if(G8NetMode_CanRecruitNpc(g_BossOctoDiablo_GameConfig)){if(BossOctoDiablo_AreTentaclesReady(owner)||OV_U32_AT(self, 12)>600)StageStateMachine_QueueDefault(state);}else{if(BossOctoDiablo_AreTentaclesReady(owner)&&OV_S32_AT(self, 16)==0){unsigned id=G10_LocalPlayerGetId();BossOctoDiablo_AiDispatchValue(state,id);OV_S32_AT(self, 16)=1;}if(GameConfig_IsLocalPlayerContext(g_BossOctoDiablo_GameConfig)&&BossOctoDiablo_AiAllPlayersReady(state)){unsigned packet[2];Mem_FillZeroBytes(packet,0,8);packet[1]=~0U;Mem_FillZeroBytes(packet,0,8);packet[1]=~0U;*OV_U8PTR(packet)=2;BossOctoDiablo_AiDispatchPayload(state,packet);}if((OV_S8_AT(state, 0x10c)==2||OV_U32_AT(self, 12)>600)&&BossOctoDiablo_AreTentaclesReady(owner))StageStateMachine_QueueDefault(state);}OV_U32_AT(self, 12)+=1;}
