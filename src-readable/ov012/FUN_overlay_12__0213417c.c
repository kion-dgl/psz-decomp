// FUN_overlay_12__0213417c - readable. matched: src/ov012/FUN_overlay_12__0213417c.c
/* Return whether an item key identifies weapon subcategory 0x11 (mag/special table). */
#define OV_SELF_0213417C
#include "psz_ov012_c.h"

#ifdef __cplusplus
extern "C" {
#endif

int CityFacC_ShopStock_IsSpecialWeapon(unsigned char *obj)
{
    int cur_zero = OV_BOOL_TEST(obj[0] == 0);
    if (cur_zero && obj[1] == 0x11)
        return 1;
    return 0;
}

#ifdef __cplusplus
}
#endif
