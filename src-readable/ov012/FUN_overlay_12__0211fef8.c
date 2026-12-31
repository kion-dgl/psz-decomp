// FUN_overlay_12__0211fef8 - readable. matched: src/ov012/FUN_overlay_12__0211fef8.c
/* Process up/down D-pad input to scroll the quest list and play cursor SFX. */
#define OV_SELF_0211FEF8
#define OV012A_V_STAGEAUDIO_PLAYCUE_1
#include "psz_ov012_a.h"

void CityFacA_QuestListHandleScroll(char *self){
    unsigned previous=OV012A_DEREF_U32(self+3032);
    if(Pad_IsHeld(128)){
        StageAudio_PlayCue(0,2,0,0,-1);
        OV012A_DEREF_U32(self+3028)+=1;
        if(OV012A_DEREF_S32(self+3028)>=OV012A_DEREF_S32(self+3020))OV012A_DEREF_U32(self+3028)=0;
        CityFacA_ScrollWindowClamp(self+3020);
        if(previous!=OV012A_DEREF_U32(self+3032)){OV012A_DEREF_U32(self+28)=20;OV012A_DEREF_U32(self+3036)=1;}
        return;
    }
    if(Pad_IsHeld(64)){
        StageAudio_PlayCue(0,2,0,0,-1);
        OV012A_DEREF_U32(self+3028)-=1;
        if(OV012A_DEREF_S32(self+3028)<0)OV012A_DEREF_U32(self+3028)=OV012A_DEREF_U32(self+3020)-1;
        CityFacA_ScrollWindowClamp(self+3020);
        if(previous!=OV012A_DEREF_U32(self+3032)){OV012A_DEREF_U32(self+28)=10;OV012A_DEREF_U32(self+3036)=1;}
    }
}
