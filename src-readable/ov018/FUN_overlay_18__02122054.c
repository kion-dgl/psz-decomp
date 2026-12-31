// FUN_overlay_18__02122054 - readable. matched: src/ov018/FUN_overlay_18__02122054.c
/* Reload the auxiliary keyboard page sprite slot when switching to a different page. */
#define OV_SELF_02122054
#include "psz_ov018.h"

void WirelessMenu_KbSwapPageSprite(char *kb, unsigned int old_page, unsigned int new_page)
{
    const char *asset_name = 0;
    void *shared_dir;
    if (new_page == old_page)
        return;
    if (asset_name == 0)
        return;
    if (OV_S32_AT(kb, 248) != -1) {
        G2dResMgr_ReleaseHandle(G2dResMgr_GetInstance(), kb + 248);
        OV_S32_AT(kb, 248) = -1;
    }
    shared_dir = g_WirelessMenu_KbSharedAsset[0];
    Res2d_LoadIndexedPalette(G2dResMgr_GetInstance(), shared_dir, 2);
    OV_S32_AT(kb, 248) = G10_GfxLoadSubAsset(G2dResMgr_GetInstance(), 0, shared_dir, 2);
}
