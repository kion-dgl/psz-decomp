// FUN_overlay_12__02134000 - readable. matched: src/ov012/FUN_overlay_12__02134000.c
/* Return whether the global shop item info window singleton exists and is active. */
#define OV_SELF_02134000
#include "psz_ov012_c.h"

int CityFacC_ShopInfoWin_IsReady(void)
{
    unsigned int *ptr=g_CityFacC_ShopInfoWinInst;
    if(ptr)return ptr[16]==1;
    return 0;
}
