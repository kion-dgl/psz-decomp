// FUN_overlay_4__02122c48 - readable. matched: src/ov004/FUN_overlay_4__02122c48.c
/* Lazily draw visible Mag names and submit primary item badges for each row. */
#define OV_SELF_02122C48
#include "psz_ov004.h"

void FieldHud_MagMenuDrawMagRows(int *self) {
    char name[28];
    FieldHudPair point, base;
    int i, y, index;
    if (!self[28]) {
        FieldHud_MagMenuClearText(self);
        for (y = 0, i = 0; i < 5; i++, y += 13) {
            index = i + self[22];
            if (index < self[8]) {
                name[0] = 0;
                if (ItemName_FormatFull(name, g_FieldHud_MagMenuRows + index * 24, 0) == 1) {
                    TextLayer_DrawControlStr(OV_VPTR(self[27]), OV_PTR(signed char *, name), 15, y, 2);
                    self[28] = 1;
                }
            }
        }
    }
    y = 0;
    i = 0;
    base = *(const FieldHudPair *)(g_FieldHud_MagMenuCoords + 9);
    for (; i < 5; i++, y += 13) {
        index = i + self[22];
        if (index < self[8]) {
            void *mgr;
            point = base;
            point.y = (y + 252) << 12;
            index *= 24;
            index = OV004_VOL_S32(index);
            mgr = ItemInfoWin_GetInstance();
            ItemStatBox_DrawPrimaryBadge(mgr, g_FieldHud_MagMenuRows + index, OV_S32_AT(g_FieldHud_MagMenuRows + index, 16), &point);
        }
    }
}
