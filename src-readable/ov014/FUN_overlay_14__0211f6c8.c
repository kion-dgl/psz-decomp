// FUN_overlay_14__0211f6c8 - readable. matched: src/ov014/FUN_overlay_14__0211f6c8.c
/* Reload the page-specific sprite handle when switching layouts (currently no-op on null asset). */
#define OV_SELF_0211F6C8
#include "psz_ov014.h"

void MainMenu_KbSwapPageSprite(MainMenuKb *kb, unsigned int prev_layout, unsigned int next_layout)
{
    const char *asset_name = 0;
    void *palette_dir;

    if (next_layout == prev_layout)
        return;
    if (asset_name == 0)
        return;
    if (kb->sprite_handles[3] != -1) {
        G2dResMgr_ReleaseHandle(G2dResMgr_GetInstance(), &kb->sprite_handles[3]);
        kb->sprite_handles[3] = -1;
    }
    palette_dir = g_MainMenu_KbAssetPaths[3];
    Res2d_LoadIndexedPalette(G2dResMgr_GetInstance(), palette_dir, 2);
    kb->sprite_handles[3] = G10_GfxLoadSubAsset(G2dResMgr_GetInstance(), 0, palette_dir, 2);
}
