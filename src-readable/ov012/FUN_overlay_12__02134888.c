// FUN_overlay_12__02134888 - readable. matched: src/ov012/FUN_overlay_12__02134888.c
/* Forward the network field readiness check for shop exit validation. */
#define OV_SELF_02134888
#include "psz_ov012_c.h"

int CityFacC_ShopStock_CanLeaveShop(void)
{
    return CityFacC_ShopStock_IsNetFieldReady();
}
