// FUN_overlay_12__021299d0 - readable. matched: src/ov012/FUN_overlay_12__021299d0.c
/* Poll party slot presence, cursor movement, and fade state in the trade lobby. */
#define OV_SELF_021299D0
#include "psz_ov012_b.h"

#ifdef __cplusplus
extern "C" {
#endif

void CityFacB_TradeLobby_Update(int *self)
{
    int old,i;
    if(self[16]!=1||!self[9])return;
    if(self[25]){
        if(self[23])CityFac_ItemCard_Create(OV_VPTR(self[6]),2);
        self[16]=2;CityFac_Task_MarkDone(self);return;
    }
    if(CityFac_UiInput_IsBlocked()){(OV_PTR(Scope_overlay_12__021299d0 *, self))->invoke();return;}
    old=self[18];self[18]=0;
    for(i=0;i<4;i++)if(self[19+i]){if(!G9PartySlot_GetState(i))self[19+i]=0;else self[18]++;}
    if(old!=self[18])self[24]=1;
    if(self[26]){self[26]=0;CityFacB_TradeMgr_SendPresence();}
    if(self[18]>0){
        if(Pad_IsHeld(128)){StageAudio_PlayCue(0,2,0,0,-1);self[17]++;}
        else if(Pad_IsHeld(64)){StageAudio_PlayCue(0,2,0,0,-1);self[17]--;}
        if(self[17]>=self[18])self[17]=0;else if(self[17]<0)self[17]=self[18]-1;
    }else self[17]=0;
}

#ifdef __cplusplus
}
#endif
