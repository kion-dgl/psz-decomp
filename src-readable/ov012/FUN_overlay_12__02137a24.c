// FUN_overlay_12__02137a24 - readable. matched: src/ov012/FUN_overlay_12__02137a24.c
/* Redraw the secondary shop root or sub-menu option labels when marked dirty. */
#define OV_SELF_02137A24
#include "psz_ov012_c.h"

void CityFacC_AltShop_DrawMenuLabels(int *self)
{
    int idx;
    if(self[4]&&G) {
        self[4]=0;
        CityFacC_TextCanvas_Clear();
        CityFacC_ShopUi_DrawFooterText(CityFacC_ShopMsg_LookupEntry(G,11));
        if(self[7]==0) {
            for(idx=0;idx<2;idx++)CityFacC_TextCanvas_DrawControlStr(CityFacC_ShopMsg_LookupEntry(G,g_CityFacC_AltShopRootLabelIds[idx]),13,31+17*idx,2);
        } else {
            for(idx=0;idx<3;idx++)CityFacC_TextCanvas_DrawControlStr(CityFacC_ShopMsg_LookupEntry(G,g_CityFacC_AltShopSubLabelIds[idx]),13,31+17*idx,2);
        }
        
    }
}
