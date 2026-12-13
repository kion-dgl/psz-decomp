// FUN_overlay_12__02133684 - readable. matched: src/ov012/FUN_overlay_12__02133684.c
/* Return 10 raised to the currently focused decimal digit position. */
#define OV_SELF_02133684
#include "psz_ov012_c.h"

unsigned int CityFacC_QtyPopup_GetDigitStep(int *obj)
{
    unsigned int out_status=1;
    int idx;
    for(idx=0;idx<obj[24];idx++)out_status*=10;
    return out_status;
}
