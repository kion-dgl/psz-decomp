// FUN_overlay_12__02134a90 - readable. matched: src/ov012/FUN_overlay_12__02134a90.c
/* Enable sub-screen BG3 and load one of the 7 sub-screen shop background graphics. */
#define OV_SELF_02134A90
#include "psz_ov012_c.h"

#ifdef __cplusplus
extern "C" {
#endif

void CityFacC_ShopBg_LoadSubBg(void *obj, int index)
{
    GXS_SetVisiblePlane(GXS_GetVisiblePlane() | 8);
    OV012C_REG_SUB_BG3CNT = (OV012C_REG_SUB_BG3CNT & 0x43) | 0x190;
    if (index >= 0 && index < 7)
        G2dBgLayer_LoadSync(obj, g_CityFacC_ShopSubBgPaths[index], 7, 1, 4);
}

#ifdef __cplusplus
}
#endif
