// FUN_overlay_12__02133ac4 - readable. matched: src/ov012/FUN_overlay_12__02133ac4.c
/* Clear the text canvas surfaces and reset the active item slot in the info window. */
#define OV_SELF_02133AC4
#include "psz_ov012_c.h"

void CityFacC_ShopInfoWin_ClearSurfaces(int clearSecond)
{
    char *state_ptr=g_CityFacC_ShopInfoWinInst;
    if(state_ptr && *OV012C_S32PTR((state_ptr+64))==1) {
        TextBoxCanvas_ClearSurface(state_ptr+76,0);
        if(clearSecond)TextBoxCanvas_ClearSurface(state_ptr+136,0);
        TextBoxCanvas_ClearSurface(state_ptr+196,0);
        BattleItemEntry_Clear(state_ptr+316);
        if(!*OV012C_S32PTR((state_ptr+352)))ItemInfoSlot_CopyAndSetMeta(ItemInfoWin_GetInstance(),state_ptr+316,0,-1);
        *OV012C_S32PTR((state_ptr+344))=0;
    }
}
