// FUN_overlay_4__02122168 - readable. matched: src/ov004/FUN_overlay_4__02122168.c
/* Rebuild the Mag feed list, preserve the selected slot, and refresh row text. */
#define OV_SELF_02122168
#include "psz_ov004.h"

void FieldHud_MagMenuRefreshList(int *menu)
{
    int row_idx, delta;

    FieldHud_MagMenuBuildMagList(menu);
    for (row_idx = 0; row_idx < 80; row_idx++) {
        if (menu[4] == g_FieldHud_MagMenuRows[row_idx][4]) {
            menu[21] = row_idx;
            delta = row_idx - menu[22];
            if (delta >= 5)
                menu[22] = row_idx - 4;
            if (delta < 0)
                menu[22] = menu[21];
            break;
        }
    }
    FieldHud_MagMenuClearText(menu);
    ItemInfoWin_HideLabels(ItemInfoWin_GetInstance());
    menu[24] = 0;
    menu[7] = menu[6];
    menu[6] = 4;
    FieldHud_MagMenuDrawFrame(menu);
    FieldHud_MagMenuDrawMagRows(menu);
}
