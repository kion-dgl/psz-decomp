// FUN_overlay_12__021326c4 - readable. matched: src/ov012/FUN_overlay_12__021326c4.c
/* Handle tab switching (L/R), item cursor navigation, and detail view toggling. */
#define OV_SELF_021326C4
#include "psz_ov012_c.h"

void CityFacC_ShopList_UpdateInput(unsigned char *self)
{
    int old_tab,old_view,repeat;
    if(*OV012C_S32PTR((self+92))!=1||!*OV012C_S32PTR((self+36)))return;
    old_tab=*OV012C_S32PTR((self+96));
    old_view=*OV012C_S32PTR((self+112));
    if(*OV012C_S32PTR((self+80))) {
        if(Pad_IsHeld(16)) {
            StageAudio_PlayCue(0,2,0,0,-1);
            *OV012C_S32PTR((self+192))=3;
            *OV012C_S32PTR((self+96))+=1;
            if(*OV012C_S32PTR((self+96))>=4)*OV012C_S32PTR((self+96))=0;
        } else if(Pad_IsHeld(32)) {
            StageAudio_PlayCue(0,2,0,0,-1);
            *OV012C_S32PTR((self+188))=3;
            *OV012C_S32PTR((self+96))-=1;
            if(*OV012C_S32PTR((self+96))<0)*OV012C_S32PTR((self+96))=3;
        }
        
    }
    CityFacC_ShopList_LoadTabScroll(self+196+*OV012C_S32PTR((self+96))*4012,self+100);
    if(*OV012C_S32PTR((self+196+*OV012C_S32PTR((self+96))*4012+4000))>0) {
        repeat=InputPad_TestHeldMask(1024);
        if(Pad_IsHeld(128)) {
            StageAudio_PlayCue(0,2,0,0,-1);
            *OV012C_S32PTR((self+108))+=CityFacC_ScrollList_GetPageStep(self+100,repeat);
            if(*OV012C_S32PTR((self+108))>=*OV012C_S32PTR((self+100)))*OV012C_S32PTR((self+108))=0;
            CityFacC_ScrollList_ClampSelection(self+100);
        } else if(Pad_IsHeld(64)) {
            StageAudio_PlayCue(0,2,0,0,-1);
            *OV012C_S32PTR((self+108))-=CityFacC_ScrollList_GetPageStep(self+100,repeat);
            if(*OV012C_S32PTR((self+108))<0)*OV012C_S32PTR((self+108))=*OV012C_S32PTR((self+100))-1;
            CityFacC_ScrollList_ClampSelection(self+100);
        }
        
    }
    CityFacC_ShopList_SaveTabScroll(self+196+*OV012C_S32PTR((self+96))*4012,self+100);
    if(old_view!=*OV012C_S32PTR((self+112))||old_tab!=*OV012C_S32PTR((self+96)))*OV012C_S32PTR((self+120))=1;
}
