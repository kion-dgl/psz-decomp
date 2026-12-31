// FUN_overlay_12__02132f70 - readable. matched: src/ov012/FUN_overlay_12__02132f70.c
/* Close the shop list panel on cancel input when cancellation is permitted. */
#define OV_SELF_02132F70
#include "psz_ov012_c.h"

int CityFacC_ShopList_OnCancel(int *self)
{
    if(self[23]!=1)return 0;
    if(self[36])return 0;
    CityFacC_ShopList_CloseOrFade(self);
    return 1;
}
