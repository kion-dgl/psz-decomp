// FUN_overlay_12__021359a4 - readable. matched: src/ov012/FUN_overlay_12__021359a4.c
/* Update the shop-sell flow: populate player inventory once loaded and poll until closed. */
#define OV_SELF_021359A4
#include "psz_ov012_c.h"

#ifdef __cplusplus
extern "C" {
#endif

int CityFacC_ShopSell_Update(int *ctx)
{
    CityFacC_ShopUi_DrawCurrencyAndBag(ctx);
    switch (ctx[2]) {
    case 0:
        if (CityFacC_ShopSell_PopulateList(ctx)) ctx[2] = 1;
    case 1:
        if (OV_BOOL_TEST(g_CityFacC_ShopListInst == 0)) return 0;
        break;
    }
    return 1;
}

#ifdef __cplusplus
}
#endif
