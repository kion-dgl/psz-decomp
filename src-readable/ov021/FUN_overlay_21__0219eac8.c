// FUN_overlay_21__0219eac8 - readable. matched: src/ov021/FUN_overlay_21__0219eac8.c
/* Spawn sequential ink burst projectiles and clean up aura effects when finished. */
#define OV_SELF_0219EAC8
#include "psz_ov021.h"

void BossOctoDiablo_State17InkBurstUpdate(void *self)
{
    void *actor=OV_VPTR_AT(self,4),*effect;
    unsigned short yaw,other,diff;
    int done;
    BossOctoVec3 position;
    switch(OV_S32_AT(self,0xc)){
    case 1:
        if(OV_S32_AT(OV_VPTR_AT(self,0x14),0x194)==5)OV_S32_AT(self,0xc)=2;
        break;
    case 2:
        yaw=OV021_VOL_U16_AT(actor, 0x108);other=OV_U16_AT(actor,0x140);done=0;
        diff=(unsigned short)((OV_S32_AT(self,0x1c)<<13)-yaw);
        if(diff>=0x8000)diff=(unsigned short)(0x10000-diff);
        if(OV_U16_AT(self,0x10)<0x200)OV_U16_AT(self,0x10)+=0x11;
        if(diff<OV_U16_AT(self,0x10))done=1;else diff=OV_U16_AT(self,0x10);
        if(OV_S32_AT(actor,0xe8)==1)diff=(unsigned short)(0x10000-diff);
        yaw=(unsigned short)(yaw+diff);other=(unsigned short)(other+diff);
        OV_U16_AT(actor,0x140)=other;
        if(g_BossOctoDiablo_PartyMgr)PreviewModelMgr_SetYaw(g_BossOctoDiablo_PartyMgr,other);
        OV_U16_AT(actor,0x108)=yaw;
        if(OV_S32_AT(self,0x18)==-1){
            if(OV_S32_AT(actor,0xe8)==1)OV_S32_AT(self,0x18)=FieldPropMgr_SpawnActor(actor,10,0,0);
            else OV_S32_AT(self,0x18)=FieldPropMgr_SpawnActor(actor,11,0,0);
            position=OV021_VEC_AT(actor,0xfc);
            effect=HandleTable_ResolveObject(actor,OV_S32_AT(self,0x18));
            if(effect){OV021_VEC_AT(effect,0x5c)=position;OV_S32_AT(effect,0xe4)|=2;OV_S32_AT(effect,0xe4)|=4;}
        }
        AudioMgr_PlayStreamSlot(26,13,0,0,4);
        if(done){
            OV_S32_AT(self,0xc)=3;BossOctoDiablo_BroadcastTentacleCmd(actor,6);
            if(OV_S32_AT(self,0x18)!=-1){effect=HandleTable_ResolveObject(actor,OV_S32_AT(self,0x18));if(effect){OV_S32_AT(effect,0xe4)|=8;AuraFx_Destroy(effect);}}
        }
        break;
    case 3:
        if(OV_S32_AT(OV_VPTR_AT(self,0x14),0x194)==0)StageStateMachine_QueueDefault(OV_VPTR_AT(self,8));
        break;
    case 0:StageStateMachine_QueueDefault(OV_VPTR_AT(self,8));break;
    }
}
