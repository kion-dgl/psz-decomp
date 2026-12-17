// FUN_overlay_12__021354a4 - readable. matched: src/ov012/FUN_overlay_12__021354a4.c
/* Construct the main shop facility scene, loading backgrounds, text canvas, and sprites. */
#define OV_SELF_021354A4
#include "psz_ov012_c.h"

void *CityFacC_ShopScene_Ctor(int *ctx, int kind)
{
    int cur_asset;
    G2dBgLayer_Ctor(ctx);
    G2dBgLayer_Ctor(ctx + 1);
    ctx[2] = -1;
    ctx[3] = 1;
    ctx[4] = 0;
    ctx[5] = 0;
    ctx[6] = -1;
    CityFacC_ShopScene_LoadAssets(ctx);
    cur_asset = 1;
    switch (kind) {
    case 7: cur_asset = 5; break;
    case 8: cur_asset = 6; break;
    }
    CityFacC_ShopBg_LoadSubBg(ctx + 1, cur_asset);
    CityFacC_TextCanvas_Create(0);
    CityFacC_ShopUi_InitSprites();
    return ctx;
}
