// FUN_overlay_4__0212d388 - readable. matched: src/ov004/FUN_overlay_4__0212d388.c
/* Draw animated left/right adjustment arrows on the selected NPC tactic row. */
#define OV_SELF_0212D388
#include "psz_ov004.h"

void FieldHud_OptionMenuDrawRowArrows(int *self) {
    int y = 0x109000, i, handle = G9UiTexMgr_GetGaugeCtx(G8PopupFont_GetBank());
    for (i = 0; i < 3; i++) {
        if (i == self[18]) {
            if (self[27 + self[18]] <= 0) {
                self[30] = 0;
                G9UiIcon_DrawAt(83, 0x76000, y, handle);
                G9UiIcon_DrawAt(82, 0xd0000, y, handle);
            } else {
                self[27 + self[18]]--;
                if (self[30] == 1) {
                    G9UiIcon_DrawAt(83, 0x76000, y, handle);
                    G9UiIcon_DrawAt(82, 0xd4000, y, handle);
                } else if (self[30] == 2) {
                    G9UiIcon_DrawAt(83, 0x72000, y, handle);
                    G9UiIcon_DrawAt(82, 0xd0000, y, handle);
                }
            }
        } else {
            G9UiIcon_DrawAt(83, 0x76000, y, handle);
            G9UiIcon_DrawAt(82, 0xd0000, y, handle);
        }
        y += 0x17000;
    }
}
