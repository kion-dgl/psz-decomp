// FUN_overlay_12__021354f4 - readable. matched: src/ov012/FUN_overlay_12__021354f4.c
/* Tear down buy/sell controllers, shop assets, BG0 VRAM, and touch-menu base. */
#define OV_SELF_021354F4
#include "psz_ov012_c.h"

void *CityFacC_ShopScene_Dtor(char *ctx)
{
    unsigned cur_size;
    void *dest;
    CityFacC_ShopSell_DestroyGlobal();
    CityFacC_ShopBuy_DestroyGlobal();
    CityFacC_ShopScene_UnloadAssets(ctx);
    CityFacC_ShopUi_DestroySprites();
    CityFacC_TextCanvas_Destroy();
    cur_size=*OV012C_U32PTR((*OV012C_CPPPTR((ctx+4))+80));
    dest=G2_GetBG0CharPtr();
    AT1_MI_CpuFillFast(0,dest,cur_size);
    cur_size=*OV012C_U32PTR((*OV012C_CPPPTR((ctx+4))+84));
    dest=G2_GetBG0ScrPtr();
    AT1_MI_CpuFillFast(0,dest,cur_size);
    UiV6_TouchMenuBaseDtor(ctx+4);
    UiV6_TouchMenuBaseDtor(ctx);
    return ctx;
}
