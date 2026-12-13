// FUN_overlay_12__021357b0 - readable. matched: src/ov012/FUN_overlay_12__021357b0.c
/* Redraw the Buy/Sell menu labels and help footer when the menu text is dirty. */
#define OV_SELF_021357B0
#include "psz_ov012_c.h"

void CityFacC_ShopScene_DrawMenuLabels(unsigned char *obj)
{
    int idx;
    if(*OV012C_S32PTR((obj+16))&&g_CityFacC_ShopSceneMsgHandle) {
        *OV012C_S32PTR((obj+16))=0;
        CityFacC_TextCanvas_Clear();
        CityFacC_ShopUi_DrawFooterText(CityFacC_ShopMsg_LookupEntry(g_CityFacC_ShopSceneMsgHandle,11));
        for(idx=0;idx<2;idx++)CityFacC_TextCanvas_DrawControlStr(CityFacC_ShopMsg_LookupEntry(g_CityFacC_ShopSceneMsgHandle,g_CityFacC_ShopMenuLabelIds[idx]),13,31+idx*17,2);
    }
}
