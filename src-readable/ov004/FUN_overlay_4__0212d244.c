// FUN_overlay_4__0212d244 - readable. matched: src/ov004/FUN_overlay_4__0212d244.c
/* Draw each NPC's three tactic radio icons and the active row or confirm cursor. */
#define OV_SELF_0212D244
#include "psz_ov004.h"

void FieldHud_OptionMenuDrawGrid(int *self) {
    int i, y = 0x109000, n;
    for (i = 0; i < self[26]; i++, y += 0x17000) {
        int j;
        int x = 0x88000;
        G9UiIcon_DrawAt(5, self[20 + i] * 0x1a000 + 557056, y, self[0]);
        for (j = 0; j < 3; j++, x += 0x1a000)
            G9UiIcon_DrawAt(4, x, y, self[0]);
    }
    n = self[18];
    if (n == 3)
        G9UiIcon_DrawAt(6, 0x33000, 0x14a000, self[0]);
    else
        G9UiIcon_DrawAt(3, 0x11000, (n * 23 + 261) << 12, self[0]);
}
