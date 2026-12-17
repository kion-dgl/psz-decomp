// FUN_overlay_7__0211f2fc - readable. matched: src/ov007/FUN_overlay_7__0211f2fc.c
/* Allocate and construct a 168-byte action menu for the selected roster entry ID. */
#define OV_SELF_0211F2FC
#include "psz_ov007.h"

void *ResultScreen_CreateActionMenu(int entry_id)
{
    void *menu = psz_new(168);

    if (menu)
        menu = ResultScreen_ActionMenuCtor(menu, entry_id);
    return menu;
}
