// FUN_overlay_12__02130f8c - readable. matched: src/ov012/FUN_overlay_12__02130f8c.c
/* Handle D-pad navigation and page-skip input for the title list viewer. */
#define OV_SELF_02130F8C
#include "psz_ov012_c.h"

void CityFacC_TitleList_UpdateInput(unsigned char *self)
{
    int old,repeat;
    if(*OV012C_S32PTR((self+64))!=1||!*OV012C_S32PTR((self+36)))return;
    old=*OV012C_S32PTR((self+892));
    repeat=InputPad_TestHeldMask(1024);
    if(Pad_IsHeld(128)) {
        StageAudio_PlayCue(0,2,0,0,-1);
        *OV012C_S32PTR((self+888))+=CityFacC_ScrollList_GetPageStep(self+880,repeat);
        if(*OV012C_S32PTR((self+888))>=*OV012C_S32PTR((self+880)))*OV012C_S32PTR((self+888))=0;
        CityFacC_ScrollList_ClampSelection(self+880);
    } else if(Pad_IsHeld(64)) {
        StageAudio_PlayCue(0,2,0,0,-1);
        *OV012C_S32PTR((self+888))-=CityFacC_ScrollList_GetPageStep(self+880,repeat);
        if(*OV012C_S32PTR((self+888))<0)*OV012C_S32PTR((self+888))=*OV012C_S32PTR((self+880))-1;
        CityFacC_ScrollList_ClampSelection(self+880);
    }
    if(old!=*OV012C_S32PTR((self+892)))*OV012C_S32PTR((self+896))=1;
}
