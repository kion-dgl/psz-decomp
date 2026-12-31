// FUN_overlay_9__0212055c - readable. matched: src/ov009/FUN_overlay_9__0212055c.c
/* Toggle a difficulty/area filter checkbox or commit non-empty masks to start matchmaking. */
#include "psz_ov009.h"

int OptionMenu_FilterMenuConfirm(OptionMenuFilterState *menu)
{
    int confirmed = 0;
    const OptionMenuFilterCell *cell;
    int group_idx;

    if (menu->phase == 0) {
        cell = OptionMenu_FilterMenuGetCell(menu);
        group_idx = cell->group;
        switch (group_idx) {
        case 0:
        case 1:
            if (menu->available[group_idx] & (1u << cell->bit))
                menu->selected[group_idx] ^= (1u << cell->bit);
            else
                StageAudio_PlayCue(0, 5, 0, 0, -1);
            break;
        case 2:
            if (menu->selected[0] && menu->selected[1]) {
                OptionMenu_FilterMenuSetPhase(menu, 1);
                OptionMenu_SetFilterMasks(menu->selected[0], menu->selected[1]);
                confirmed = 1;
            } else
                StageAudio_PlayCue(0, 5, 0, 0, -1);
            break;
        }
    }
    return confirmed;
}
