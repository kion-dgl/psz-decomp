// FUN_overlay_12__0212d77c - readable. matched: src/ov012/FUN_overlay_12__0212d77c.c
/* Restore the overlay indicator and release the Wi-Fi signal sprite handle. */
#define OV_SELF_0212D77C
#include "psz_ov012_b.h"

void CityFacB_CatalogUi_UnloadWifiIcon(void) {
    CityFacB_CatalogUi_SetOverlayIndicator(1);
    if(G8NetMode_IsMultiplayer(OV012B_SYM_VPTR(g_Arm9_NetSessionCtx)))G2dResMgr_ReleaseHandle(G2dResMgr_GetInstance(),g_CityFacB_CatalogWifiHandle);
}
