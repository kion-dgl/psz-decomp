// FUN_overlay_12__0212e798 - readable. matched: src/ov012/FUN_overlay_12__0212e798.c
/* Initialize preview assets and poll scrolling input for the Quest Record view. */
#define OV_SELF_0212E798
#include "psz_ov012_b.h"

void CityFacB_QuestCatalog_Update(unsigned char *self) {
    int old,repeat;
    if(*OV_S32PTR((self+64))!=1||!*OV_S32PTR((self+36)))return;
    if(*OV_S32PTR((self+536))) {
        CityFacB_QuestPreview_LoadAssets(self+544);
        CityFacB_CatalogUi_LoadWifiIcon(0);
        CityFac_Task_StartFade(self,1);
        g_CityFacB_CatalogUiState=*OV_S32PTR((self+8));
        *OV_S32PTR((self+536))=0;
    } else {
        old=*OV_S32PTR((self+532));
        if(*OV_S32PTR((self+520))>0) {
            repeat=InputPad_TestHeldMask(1024);
            if(Pad_IsHeld(128)) {
                StageAudio_PlayCue(0,2,0,0,-1);
                *OV_S32PTR((self+528))+=CityFacB_Scroll_GetStepSize(self+520,repeat);
                if(*OV_S32PTR((self+528))>=*OV_S32PTR((self+520)))*OV_S32PTR((self+528))=0;
                CityFac_ScrollState_Clamp(self+520);
            } else if(Pad_IsHeld(64)) {
                StageAudio_PlayCue(0,2,0,0,-1);
                *OV_S32PTR((self+528))-=CityFacB_Scroll_GetStepSize(self+520,repeat);
                if(*OV_S32PTR((self+528))<0)*OV_S32PTR((self+528))=*OV_S32PTR((self+520))-1;
                CityFac_ScrollState_Clamp(self+520);
            }
        }
        if(old!=*OV_S32PTR((self+532)))*OV_S32PTR((self+540))=1;
    }
}
