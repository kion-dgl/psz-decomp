// FUN_overlay_12__021350cc - readable. matched: src/ov012/FUN_overlay_12__021350cc.c
/* Draw the shop mode title banner and footer help line for Meseta or Photon Drop shops. */
#define OV_SELF_021350CC
#include "psz_ov012_c.h"

#ifdef __cplusplus
extern "C" {
#endif

void CityFacC_ShopUi_DrawShopTitleAndHelp(unsigned char *obj)
{
    int cur_heading = 4, footer = 12;
    if (is_mode4()) {
        cur_heading = 9;
        footer = 14;
    }
    CityFacC_ShopUi_DrawCenteredText(CityFacC_ShopMsg_LookupEntry(obj + 12, cur_heading), 60, g_CityFacC_ShopTitlePos);
    CityFacC_TextCanvas_DrawControlStr(CityFacC_ShopMsg_LookupEntry(obj + 12, footer), 18, 177, 2);
}

#ifdef __cplusplus
}
#endif
