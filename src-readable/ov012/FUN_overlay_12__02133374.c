// FUN_overlay_12__02133374 - readable. matched: src/ov012/FUN_overlay_12__02133374.c
/* Clear the global quantity picker pointer and destroy the base task. */
#define OV_SELF_02133374
#include "psz_ov012_c.h"

void *CityFacC_QtyPopup_Dtor(void *obj)
{
    if (obj == g_CityFacC_QtyPopupInst) g_CityFacC_QtyPopupInst = 0;
    CityFacC_FacTask_DtorB(obj);
    return obj;
}
