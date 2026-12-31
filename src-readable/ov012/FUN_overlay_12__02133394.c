// FUN_overlay_12__02133394 - readable. matched: src/ov012/FUN_overlay_12__02133394.c
/* Destroy the quantity picker popup and free its heap allocation. */
#define OV_SELF_02133394
#include "psz_ov012_c.h"

void *CityFacC_QtyPopup_DelDtor(void *obj)
{
    if (obj == g_CityFacC_QtyPopupInst) g_CityFacC_QtyPopupInst = 0;
    CityFacC_FacTask_DtorB(obj);
    psz_free_secondary(obj);
    return obj;
}
