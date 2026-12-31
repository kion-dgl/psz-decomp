// FUN_overlay_7__0211f540 - readable. matched: src/ov007/FUN_overlay_7__0211f540.c
/* Release action menu canvases, sprite handles, and BG layers, then free the menu allocation. */
#define OV_SELF_0211F540
#include "psz_ov007.h"

void *ResultScreen_ActionMenuDelete(ResultScreenActionMenuRes *menu)
{
    int slot_idx;
    char *menu_bytes = OV_CPTR(menu);

    menu->vtbl = g_ResultScreen_ActionMenuVtable;
    TextBoxCanvas_ClearSurface(menu_bytes + 20, 0);
    PaletteFade_Reset(menu_bytes + 20);
    TextBoxCanvas_ClearSurface(menu_bytes + 80, 0);
    PaletteFade_Reset(menu_bytes + 80);
    for (slot_idx = 0; slot_idx < 2; slot_idx++)
        if (menu->sprite_ids[slot_idx] != -1)
            G2dResMgr_ReleaseHandle(G2dResMgr_GetInstance(), &menu->sprite_ids[slot_idx]);
    ResultScreen_ActionMenuCleanupGfx(menu_bytes);
    PaletteFade_NullCallback(menu_bytes + 80);
    PaletteFade_NullCallback(menu_bytes + 20);
    UiV6_TouchMenuBaseDtor(menu_bytes + 16);
    psz_delete(menu_bytes);
    return menu_bytes;
}
