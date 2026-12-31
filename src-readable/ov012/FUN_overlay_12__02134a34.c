// FUN_overlay_12__02134a34 - readable. matched: src/ov012/FUN_overlay_12__02134a34.c
/* Load one of the two main-screen shop background graphics synchronously. */
#define OV_SELF_02134A34
#include "psz_ov012_c.h"

void CityFacC_ShopBg_LoadMainBg(void *obj, int index)
{
    if(index>=0 && index<2)G2dBgLayer_LoadSync(obj,(OV012C_CVPPTR(g_CityFacC_ShopMainBgPaths))[index],3,1,4);
}
