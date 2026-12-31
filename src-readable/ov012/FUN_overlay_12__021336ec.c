// FUN_overlay_12__021336ec - readable. matched: src/ov012/FUN_overlay_12__021336ec.c
/* Close the quantity picker popup immediately when cancel is pressed. */
#define OV_SELF_021336EC
#include "psz_ov012_c.h"

int CityFacC_QtyPopup_OnCancel(void *self)
{
    CityFacC_FacTask_InvokeDestroy(self);
    return 1;
}
