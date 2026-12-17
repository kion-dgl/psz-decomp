// FUN_overlay_12__02135864 - readable. matched: src/ov012/FUN_overlay_12__02135864.c
/* Configure main BG1/BG3 registers and load the shop root menu background. */
#define OV_SELF_02135864
#include "psz_ov012_c.h"

void CityFacC_ShopScene_LoadMainBg(void *obj)
{
    OvVu16 *reg_ptr;
    G2_SetVisiblePlaneMask(2);
    reg_ptr = OV012C_REG_MAIN_BG1CNT_PTR;
    *reg_ptr = (*reg_ptr & 0x43) | 4;
    G2_SetVisiblePlaneMask(8);
    reg_ptr = OV_REG_BG3CNT_MAIN;
    *reg_ptr = (*reg_ptr & 0x43) | 0x190;
    G2dBgLayer_LoadSync(obj,OV_VPTR(((unsigned int)g_CityFacC_ShopMainBgPath)),3,1,4);
}
