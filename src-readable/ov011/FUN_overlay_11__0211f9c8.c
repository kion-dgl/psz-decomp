// FUN_overlay_11__0211f9c8 - readable. matched: src/ov011/FUN_overlay_11__0211f9c8.c
/* Reload page-specific keyboard sprite slot if a distinct page asset name is configured. */
#define OV_SELF_0211F9C8
#include "psz_ov011.h"

void CharCreate_KbSwapPageSprite(CharCreateKb *kb, unsigned int old_page, unsigned int new_page)
{
    const char *asset_name = 0;
    void *dir_path;

    if (new_page == old_page)
        return;
    if (asset_name == 0)
        return;
    if (kb->sprite_handles[3] != -1) {
        G2dResMgr_ReleaseHandle(G2dResMgr_GetInstance(), &kb->sprite_handles[3]);
        kb->sprite_handles[3] = -1;
    }
    dir_path = g_CharCreate_KbDirPath;
    Res2d_LoadIndexedPalette(G2dResMgr_GetInstance(), dir_path, 2);
    kb->sprite_handles[3] = G10_GfxLoadSubAsset(G2dResMgr_GetInstance(), 0, dir_path, 2);
}
