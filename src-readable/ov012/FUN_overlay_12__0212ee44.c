// FUN_overlay_12__0212ee44 - readable. matched: src/ov012/FUN_overlay_12__0212ee44.c
/* Poll D-pad and shoulder-page scrolling across the discovered enemy list. */
#define OV_SELF_0212EE44
#include "psz_ov012_b.h"

void CityFacB_Bestiary_PollListScroll(unsigned char *self) {
    int repeat=InputPad_TestHeldMask(1024);
    if(Pad_IsHeld(128)) {
        StageAudio_PlayCue(0,2,0,0,-1);
        *OV_S32PTR((self+236))+=CityFacB_Scroll_GetStepSize(self+228,repeat);
        if(*OV_S32PTR((self+236))>=*OV_S32PTR((self+228)))*OV_S32PTR((self+236))=0;
        CityFac_ScrollState_Clamp(self+228);
    } else if(Pad_IsHeld(64)) {
        StageAudio_PlayCue(0,2,0,0,-1);
        *OV_S32PTR((self+236))-=CityFacB_Scroll_GetStepSize(self+228,repeat);
        if(*OV_S32PTR((self+236))<0)*OV_S32PTR((self+236))=*OV_S32PTR((self+228))-1;
        CityFac_ScrollState_Clamp(self+228);
    }
}
