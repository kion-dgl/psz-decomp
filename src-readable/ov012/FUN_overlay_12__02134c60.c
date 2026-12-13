// FUN_overlay_12__02134c60 - readable. matched: src/ov012/FUN_overlay_12__02134c60.c
/* Update the shop-buy flow: populate stock once loaded and poll until the list closes. */
#define OV_SELF_02134C60
#include "psz_ov012_c.h"

#ifdef __cplusplus
extern "C" {
#endif

int CityFacC_ShopBuy_Update(int *ctx)
{
    CityFacC_ShopUi_DrawCurrencyAndBag(ctx);
    switch (ctx[2]) {
    case 0:
        if (CityFacC_ShopBuy_PopulateList(ctx)) ctx[2] = 1;
    case 1:
        if (OV_BOOL_TEST(g_CityFacC_ShopListInst == 0)) return 0;
        break;
    }
    return 1;
}

#ifdef __cplusplus
}
#endif
