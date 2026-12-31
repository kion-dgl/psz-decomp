// FUN_overlay_12__0212fc60 - readable. matched: src/ov012/FUN_overlay_12__0212fc60.c
/* Handle D-pad navigation with page-skip repeat for the item catalog list cursor. */
#define OV_SELF_0212FC60
#include "psz_ov012_c.h"

void CityFacC_ItemCatalog_StepListCursor(unsigned char *self)
{
    int cur_repeat=InputPad_TestHeldMask(1024);
    if(Pad_IsHeld(128)) {
        StageAudio_PlayCue(0,2,0,0,-1);
        *OV012C_S32PTR((self+176))+=CityFacC_ScrollList_GetPageStep(self+168,cur_repeat);
        if(*OV012C_S32PTR((self+176))>=*OV012C_S32PTR((self+168)))*OV012C_S32PTR((self+176))=0;
        CityFacC_ScrollList_ClampSelection(self+168);
    } else if(Pad_IsHeld(64)) {
        StageAudio_PlayCue(0,2,0,0,-1);
        *OV012C_S32PTR((self+176))-=CityFacC_ScrollList_GetPageStep(self+168,cur_repeat);
        if(*OV012C_S32PTR((self+176))<0)*OV012C_S32PTR((self+176))=*OV012C_S32PTR((self+168))-1;
        CityFacC_ScrollList_ClampSelection(self+168);
    }
}
