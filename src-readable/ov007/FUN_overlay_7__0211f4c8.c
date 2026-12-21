// FUN_overlay_7__0211f4c8 - readable. matched: src/ov007/FUN_overlay_7__0211f4c8.c
/* Release action menu canvases, sprite handles, and BG layers without freeing the allocation. */
#define OV_SELF_0211F4C8
#include "psz_ov007.h"

void *ResultScreen_ActionMenuDtor(ResultScreenActionMenuRes *menu)
{
    int slot_idx;

    menu->vtbl = g_ResultScreen_ActionMenuVtable;
    TextBoxCanvas_ClearSurface(menu->header_canvas, 0);
    PaletteFade_Reset(menu->header_canvas);
    TextBoxCanvas_ClearSurface(menu->prompt_canvas, 0);
    PaletteFade_Reset(menu->prompt_canvas);
    for (slot_idx = 0; slot_idx < 2; slot_idx++)
        if (menu->sprite_ids[slot_idx] != -1)
            G2dResMgr_ReleaseHandle(G2dResMgr_GetInstance(), &menu->sprite_ids[slot_idx]);
    ResultScreen_ActionMenuCleanupGfx(menu);
    PaletteFade_NullCallback(menu->prompt_canvas);
    PaletteFade_NullCallback(menu->header_canvas);
    UiV6_TouchMenuBaseDtor(menu->bg_layer);
    return menu;
}
