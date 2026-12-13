// FUN_overlay_12__0212fd1c - readable. matched: src/ov012/FUN_overlay_12__0212fd1c.c
/* Handle item model browsing, rotation, animation toggle, and weapon/mag preview spawning. */
#define OV_SELF_0212FD1C
#include "psz_ov012_c.h"

void CityFacC_ItemCatalog_UpdateModelView(int *self)
{
    unsigned char *keys,*key;
    int *child,*part;
    void *cur_parent;
    int variant,old,i,current;
    unsigned cur_item[4];
    unsigned short angle;
    if(!self[54]){
        CityFacC_ItemCatalog_StepListCursor(self);
        keys=OV_U8PTR(self[39]);
        if(keys){
            key=keys+4*self[44];
            if(key[1]==17){
                variant=key[2];old=variant;
                if(Pad_IsHeld(16)){StageAudio_PlayCue(0,2,0,0,-1);variant++;}
                else if(Pad_IsHeld(32)){StageAudio_PlayCue(0,2,0,0,-1);variant--;}
                if(variant<0)variant=4;else if(variant>=5)variant=0;
                if(variant!=old)for(i=0;i<self[19];i++)
                    if((G8ItemKey_Hash(OV_CPTR(self[39])+4*i)==-1?E1:E0)==0)(OV_U8PTR(self[39]))[4*i+2]=(unsigned char)variant;
            }
        }
    }
    if(!self[48]||!self[39])return;
    key=OV_U8PTR(self[39])+4*self[44];
    MagMgr_GetInstance();MagMgr_UpdateStage();
    switch(self[49]){
    case 0:
        PlayerBase_StartAnimBankLoad(OV_VPTR(self[48]),key[1]);self[49]=1;return;
    case 1:
        if(PlayerBase_IsAnimBankLoading(OV_VPTR(self[48])))return;
        self[49]=2;
    case 2:break;
    default:return;
    }
    current=G8ItemKey_Hash(key);
    if(current!=G8ItemKey_Hash(self+40)){
        ItemIdKey_Copy(self+40,key);CityFacC_ItemCatalog_ReleaseMagPreview(self);self[41]=g_CityFacC_ItemModelSpinStep;
    }else if(self[41]>0){
        if(self[50])CityFacC_ItemCatalog_ReleaseMagPreview(self);
        else{
            --self[41];
            if(!self[41]){
                BattleItemEntry_Clear(cur_item);ItemIdKey_Copy(cur_item,key);
                self[50]=(int)G9WeaponMgr_CreateModel(MagMgr_GetInstance(),0,cur_item);self[51]=0;self[52]=0;
            }
        }
    }
    if(!self[50])return;
    cur_parent=*OV012C_VPPTR((OV_CPTR(self[48])+140));
    if((key[1]==17?E1:E0)==0&&!self[51]&&MagHolder_HasPrimaryRender(OV_VPTR(self[50]))){
        child=OV012C_S32PTR(self[50]);part=OV012C_S32PTR(child[5]);
        if(part&&part[12])self[51]=AttachedModel3D_AttachToParent(OV_VPTR(part[12]),cur_parent,8);
    }
    if(!self[52]&&MagHolder_HasSecondaryRender(OV_VPTR(self[50]))){
        child=OV012C_S32PTR(self[50]);part=OV012C_S32PTR(child[6]);
        if(part&&part[12])self[52]=AttachedModel3D_AttachToParent(OV_VPTR(part[12]),cur_parent,5);
    }
    angle=*OV012C_U16PTR((OV_CPTR(self[48])+192));
    if(InputPad_TestHeldMask(512))angle+=768;
    else if(InputPad_TestHeldMask(256))angle-=768;
    Participant_SetState(OV_VPTR(self[48]),angle);
    if(Pad_IsRepeatPressed(1024))CityFacC_ItemCatalog_ToggleCamZoom(self);
    CityFacC_ItemCatalog_StepCamZoom(self);
}
