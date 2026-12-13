// FUN_overlay_12__021351e0 - readable. matched: src/ov012/FUN_overlay_12__021351e0.c
/* Close a shop confirmation dialog by handle and reset the handle to -1. */
#define OV_SELF_021351E0
#include "psz_ov012_c.h"

void CityFacC_ShopUi_CloseDialog(int *handle)
{
    CityFacC_FacDialog_DestroyById(*handle,g_CityFacC_ShopListInst);
    *handle=-1;
}
