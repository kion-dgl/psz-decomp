// FUN_overlay_10__0211e640 - readable. matched: src/ov010/FUN_overlay_10__0211e640.c
/* Construct the 6-page software keyboard character tables and 11x5 key grids. */
#define OV_SELF_0211E640
#include "psz_ov010.h"

WifiMenuKbTables *WifiMenu_KbTables_Ctor(WifiMenuKbTables *tables)
{
    WifiMenuKbTableSet pageSources;
    int page, col, row;
    int variantIdx;

    FbMem_ZeroBytes(tables->keyGrids, 24);
    FbMem_ZeroBytes(tables->charMaps, 96);
    pageSources = g_WifiMenu_KbPageTableSet;
    for (page = 0; page < 6; page++) {
        void *grid = psz_new(12);
        if (grid)
            grid = WifiMenu_KbKeyGrid_Ctor(grid, 11, 5, 0);
        tables->keyGrids[page] = grid;
        for (col = 0; col < 11; col++) {
            for (row = 0; row < 5; row++) {
                if (col < 10) {
                    unsigned int keyCode = OV_U16(10 * row + col);
                    if (OV_S32(keyCode) >= g_WifiMenu_KbPageCharCounts[page])
                        keyCode = 0xFFFF;
                    WifiMenu_KbKeyGrid_SetCell(tables->keyGrids[page], col, row, keyCode);
                } else {
                    WifiMenu_KbKeyGrid_SetCell(tables->keyGrids[page], col, row,
                                               g_WifiMenu_KbSideColumnKeys[page][row]);
                }
            }
        }
        for (variantIdx = 0; variantIdx < 4; variantIdx++) {
            unsigned int *entry = OV_PTR(unsigned int *, psz_new(8));
            if (entry) {
                entry[0] = pageSources.pages[page][variantIdx];
                entry[1] = g_WifiMenu_KbPageCharCounts[page];
            }
            tables->charMaps[page][variantIdx] = entry;
        }
    }
    return tables;
}
