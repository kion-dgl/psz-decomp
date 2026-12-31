// FUN_overlay_12__021375b8 - readable. matched: src/ov012/FUN_overlay_12__021375b8.c
/* Construct the secondary shop facility scene with sub-menu support and background layers. */
#define OV_SELF_021375B8
#include "psz_ov012_c.h"

void *CityFacC_AltShop_Ctor(int *ctx)
{
    G2dBgLayer_Ctor(ctx);
    G2dBgLayer_Ctor(ctx+1);
    ctx[2]=-1;
    ctx[3]=1;
    ctx[4]=0;
    ctx[5]=0;
    ctx[6]=-1;
    ctx[7]=0;
    ctx[8]=-1;
    CityFacC_AltShop_LoadAssets(ctx);
    CityFacC_ShopBg_LoadSubBg(ctx+1,0);
    CityFacC_TextCanvas_Create(0);
    CityFacC_ShopUi_InitSprites();
    return ctx;
}
