// FUN_overlay_12__02133360 - readable. matched: src/ov012/FUN_overlay_12__02133360.c
/* Destroy the active global quantity picker popup if present. */
#define OV_SELF_02133360
#include "psz_ov012_c.h"

void CityFacC_QtyPopup_DestroyGlobal(void)
{
    void *ptr=g_CityFacC_QtyPopupInst;
    if(ptr)CityFacC_FacTask_InvokeDestroy(ptr);
}
