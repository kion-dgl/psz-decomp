// FUN_overlay_12__02130964 - readable. matched: src/ov012/FUN_overlay_12__02130964.c
/* Handle D-pad scrolling and page-skip input for the play-record list. */
#define OV_SELF_02130964
#include "psz_ov012_c.h"

void CityFacC_PlayRecord_UpdateInput(unsigned char *self)
{
    int old,repeat;
    if(*OV012C_S32PTR((self+64))!=1||!*OV012C_S32PTR((self+36)))return;
    old=*OV012C_S32PTR((self+144));
    if(*OV012C_S32PTR((self+72))>0) {
        repeat=InputPad_TestHeldMask(1024);
        if(Pad_IsHeld(128)) {
            StageAudio_PlayCue(0,2,0,0,-1);
            *OV012C_S32PTR((self+140))+=CityFacC_ScrollList_GetPageStep(self+132,repeat);
            if(*OV012C_S32PTR((self+140))>=*OV012C_S32PTR((self+132)))*OV012C_S32PTR((self+140))=0;
            CityFacC_ScrollList_ClampSelection(self+132);
        } else if(Pad_IsHeld(64)) {
            StageAudio_PlayCue(0,2,0,0,-1);
            *OV012C_S32PTR((self+140))-=CityFacC_ScrollList_GetPageStep(self+132,repeat);
            if(*OV012C_S32PTR((self+140))<0)*OV012C_S32PTR((self+140))=*OV012C_S32PTR((self+132))-1;
            CityFacC_ScrollList_ClampSelection(self+132);
        }
        
    }
    if(old!=*OV012C_S32PTR((self+144)))*OV012C_S32PTR((self+148))=1;
}
