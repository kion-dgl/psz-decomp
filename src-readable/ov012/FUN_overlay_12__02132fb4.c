// FUN_overlay_12__02132fb4 - readable. matched: src/ov012/FUN_overlay_12__02132fb4.c
/* Load the required UI sprite banks on first frame and start the shop list fade-in. */
#define OV_SELF_02132FB4
#include "psz_ov012_c.h"

void CityFacC_ShopList_StepState(int *self)
{
    if(self[23]==0){
        CityFacC_ShopList_ClearTextRect(self);CityFacC_SpriteMgr_LoadSlot(0);CityFacC_SpriteMgr_LoadSlot(1);
        if(self[19]==0)CityFacC_SpriteMgr_LoadSlot(2);else if(self[19]==1)CityFacC_SpriteMgr_LoadSlot(5);
        if(self[18])((void (*)(void))self[18])();
        if(!self[31])CityFacC_FacTask_StartFadeIn(self,1);
        self[23]=1;
    }else if(self[23]==2)CityFacC_FacTask_InvokeDestroy(self);
}
