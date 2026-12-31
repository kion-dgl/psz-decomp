// FUN_overlay_12__02131464 - readable. matched: src/ov012/FUN_overlay_12__02131464.c
/* Handle D-pad navigation and page-skip input for the unclaimed title-reward list. */
#define OV_SELF_02131464
#include "psz_ov012_c.h"

void CityFacC_TitleReward_UpdateInput(unsigned char *self)
{
    int old,repeat;
    if(!*OV012C_S32PTR((self+36))||*OV012C_S32PTR((self+68))<=0)return;
    old=*OV012C_S32PTR((self+488));
    repeat=InputPad_TestHeldMask(1024);
    if(Pad_IsHeld(128)) {
        StageAudio_PlayCue(0,2,0,0,-1);
        *OV012C_S32PTR((self+484))+=CityFacC_ScrollList_GetPageStep(self+476,repeat);
        if(*OV012C_S32PTR((self+484))>=*OV012C_S32PTR((self+476)))*OV012C_S32PTR((self+484))=0;
        CityFacC_ScrollList_ClampSelection(self+476);
    } else if(Pad_IsHeld(64)) {
        StageAudio_PlayCue(0,2,0,0,-1);
        *OV012C_S32PTR((self+484))-=CityFacC_ScrollList_GetPageStep(self+476,repeat);
        if(*OV012C_S32PTR((self+484))<0)*OV012C_S32PTR((self+484))=*OV012C_S32PTR((self+476))-1;
        CityFacC_ScrollList_ClampSelection(self+476);
    }
    if(old!=*OV012C_S32PTR((self+488)))*OV012C_S32PTR((self+492))=1;
}
