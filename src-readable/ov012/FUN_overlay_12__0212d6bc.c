// FUN_overlay_12__0212d6bc - readable. matched: src/ov012/FUN_overlay_12__0212d6bc.c
/* Hide the status indicator and load the multiplayer Wi-Fi signal sprite. */
#define OV_SELF_0212D6BC
#include "psz_ov012_b.h"

void CityFacB_CatalogUi_LoadWifiIcon(int flag) {
    CityFacB_CatalogUi_SetOverlayIndicator(0);
    if (G8NetMode_IsMultiplayer(&g_Arm9_NetSessionCtx)) {
        void *ptr = &g_CityFacB_CatalogWifiAssetPath;
        int mode = flag ? 1 : 2;
        g_CityFacB_CatalogUiState[3] = G10_GfxLoadSubAsset(G2dResMgr_GetInstance(), ptr, ptr, mode);
        g_CityFacB_CatalogUiState[4] = flag;
    }
}
