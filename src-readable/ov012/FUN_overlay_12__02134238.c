// FUN_overlay_12__02134238 - readable. matched: src/ov012/FUN_overlay_12__02134238.c
/* Resolve the loaded shop NARC policy/price tables and generate shop inventory stock. */
#define OV_SELF_02134238
#include "psz_ov012_c.h"

void CityFacC_ShopStock_FinishNarcLoad(int *self)
{
    if((OV012C_S32PTR(self[4]))[1]==2) {
        self[6]=(int)Rel_ResolveTable(NARC_GetFileByIndex(OV_VPTR(self[4]),0));
        self[5]=(int)Rel_ResolveTable(NARC_GetFileByIndex(OV_VPTR(self[4]),1));
        if(CityFacC_ShopStock_GenerateStock(self))self[0]=2;
        else CityFacC_ShopStock_Destroy();
    }
}
