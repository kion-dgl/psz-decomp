// FUN_overlay_12__0212e260 - readable. matched: src/ov012/FUN_overlay_12__0212e260.c
/* Poll D-pad and shoulder-page scrolling in the Item Collection list. */
#define OV_SELF_0212E260
#include "psz_ov012_b.h"

void CityFacB_ItemCatalog_Update(unsigned char *self) {
    int old,repeat;
    if(*OV_S32PTR((self+64))!=1||!*OV_S32PTR((self+36)))return;
    old=*OV_S32PTR((self+180));
    repeat=InputPad_TestHeldMask(1024);
    if(Pad_IsHeld(128)) {
        StageAudio_PlayCue(0,2,0,0,-1);
        *OV_S32PTR((self+176))+=CityFacB_Scroll_GetStepSize(self+168,repeat);
        if(*OV_S32PTR((self+176))>=*OV_S32PTR((self+168)))*OV_S32PTR((self+176))=0;
        CityFac_ScrollState_Clamp(self+168);
    } else if(Pad_IsHeld(64)) {
        StageAudio_PlayCue(0,2,0,0,-1);
        *OV_S32PTR((self+176))-=CityFacB_Scroll_GetStepSize(self+168,repeat);
        if(*OV_S32PTR((self+176))<0)*OV_S32PTR((self+176))=*OV_S32PTR((self+168))-1;
        CityFac_ScrollState_Clamp(self+168);
    }
    if(old!=*OV_S32PTR((self+180)))*OV_S32PTR((self+184))=1;
}
