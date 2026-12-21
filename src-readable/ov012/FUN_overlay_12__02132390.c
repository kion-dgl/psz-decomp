// FUN_overlay_12__02132390 - readable. matched: src/ov012/FUN_overlay_12__02132390.c
/* Return whether the global shop item list panel singleton is active. */
#define OV_SELF_02132390
#include "psz_ov012_c.h"

int CityFacC_ShopList_IsActive(void)
{
    unsigned int *ptr=g_CityFacC_ShopListInst;
    if (ptr)
        return ptr[23] != 0;
    return 0;
}
