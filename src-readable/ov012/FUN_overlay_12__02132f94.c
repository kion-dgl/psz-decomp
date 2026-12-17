// FUN_overlay_12__02132f94 - readable. matched: src/ov012/FUN_overlay_12__02132f94.c
/* Clear the shop list panel's text canvas bounding rectangle. */
#define OV_SELF_02132F94
#include "psz_ov012_c.h"

void CityFacC_ShopList_ClearTextRect(unsigned int *obj)
{
    CityFacC_TextCanvas_FillRect(obj[37],obj[38],obj[39],OV_CPTR(obj[40])+8);
}
