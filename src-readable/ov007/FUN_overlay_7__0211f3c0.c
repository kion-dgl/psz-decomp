// FUN_overlay_7__0211f3c0 - readable. matched: src/ov007/FUN_overlay_7__0211f3c0.c
/* Construct the action menu, setup graphics and canvases, compute available options, and draw root. */
#define OV_SELF_0211F3C0
#include "psz_ov007.h"

void *ResultScreen_ActionMenuCtor(char *menu, int entry_id)
{
    int slot_idx;
    void *detail_panel;
    signed char *record;

    ShopRangeCursor_Ctor(menu, 2, 1);
    OV_VPTR_AT(menu, 0) = g_ResultScreen_ActionMenuVtable;
    G2dBgLayer_Ctor(menu + 16);
    PaletteFade_Ctor(menu + 20);
    PaletteFade_Ctor(menu + 80);
    FbMem_ZeroBytes(menu + 140, 8);
    OV_S32_AT(menu, 148) = 1;
    OV_S32_AT(menu, 152) = entry_id;
    OV_S32_AT(menu, 156) = 0;
    OV_S32_AT(menu, 160) = 0;
    OV_S32_AT(menu, 164) = 0;
    for (slot_idx = 0; slot_idx < 2; slot_idx++)
        OV_OFF_T(int, menu, 140)[slot_idx] = -1;
    ResultScreen_ActionMenuInitGfx(menu);
    ResultScreen_ActionMenuInitCanvas(menu, menu + 20, 8, 32, 120, 32, 521);
    ResultScreen_ActionMenuInitCanvas(menu, menu + 80, 28, 64, 200, 60, 529);
    detail_panel = ResultScreen_GetDetailPanel();
    if (detail_panel)
        ResultScreen_DetailPanelShowEntry(detail_panel, OV_S32_AT(menu, 152));
    if (ResultScreen_GetEntryKind(entry_id) == 4)
        OV_U32_AT(menu, 160) |= 1;
    record = ResultScreen_GetRosterRecord(entry_id);
    if (record && record[0] == 0)
        OV_U32_AT(menu, 160) |= 2;
    ResultScreen_ActionMenuShowRoot(menu);
    return menu;
}
