// FUN_overlay_9__02120608 - readable. matched: src/ov009/FUN_overlay_9__02120608.c
/* Handle filter-grid directional navigation across 3 columns, skipping the confirm-row gap. */
#include "psz_ov009.h"

int OptionMenu_FilterMenuHandleInput(int *menu, void *event_buf, int nav_action)
{
    int moved = 0;

    if (menu[30] == 0) {
        if (nav_action == 2) {
            menu[14]--;
            moved = 1;
            if (menu[14] < 0)
                menu[14] = 2;
            else if (OptionMenu_FilterMenuGetCell(menu)->group == 2)
                menu[14] = 0;
        } else if (nav_action == 3) {
            menu[14]++;
            moved = 1;
            if (menu[14] >= 3)
                menu[14] = 0;
            else if (menu[14] == 2 && OptionMenu_FilterMenuGetCell(menu)->group == 2)
                menu[14] = 0;
        } else
            moved = ListCursor_StepDefault(menu, event_buf, nav_action);
    }
    return moved;
}
