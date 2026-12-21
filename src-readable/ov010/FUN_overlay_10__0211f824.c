// FUN_overlay_10__0211f824 - readable. matched: src/ov010/FUN_overlay_10__0211f824.c
/* Placeholder page-sprite reload hook for software-keyboard page switches. */
#define OV_SELF_0211F824
#include "psz_ov010.h"

void WifiMenu_Kb_ReloadPageSprite(char *kb, unsigned int prevPage, unsigned int nextPage)
{
    const char *assetName = 0;
    void *assetDir;

    if (nextPage == prevPage)
        return;
    if (assetName == 0)
        return;
    if (OV_S32_AT(kb, 248) != -1) {
        G2dResMgr_ReleaseHandle(G2dResMgr_GetInstance(), kb + 248);
        OV_S32_AT(kb, 248) = -1;
    }
    assetDir = g_WifiMenu_KbAssetDir;
    Res2d_LoadIndexedPalette(G2dResMgr_GetInstance(), assetDir, 2);
    OV_S32_AT(kb, 248) = G10_GfxLoadSubAsset(G2dResMgr_GetInstance(), 0, assetDir, 2);
}
