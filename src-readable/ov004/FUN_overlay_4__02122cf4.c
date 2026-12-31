// FUN_overlay_4__02122cf4 - readable. matched: src/ov004/FUN_overlay_4__02122cf4.c
/* Lazily draw visible feed item names, badges, and stack counts for the active tab. */
#define OV_SELF_02122CF4
#include "psz_ov004.h"

typedef struct {
    int pad0[9];
    int counts[8];
    int offsets[6];
    int tab;
    int pad60[3];
    void *win;
    int ready;
} FieldHud_MagMenuDrawFeedRows_Self;

void FieldHud_MagMenuDrawFeedRows(FieldHud_MagMenuDrawFeedRows_Self *self) {
    char text[28];
    FieldHudPair iconpos;
    FieldHudPair numpos;
    FieldHudKey4 key;
    FieldHudPair iconbase;
    FieldHudPair numBase;
    int i, y, y2, yfx;

    if (self->ready == 0) {
        FieldHud_MagMenuClearText(self);
        for (y = 0, i = 0; i < 5; i++, y += 13) {
            int idx = i + self->offsets[self->tab];
            if (idx < self->counts[self->tab]) {
                text[0] = 0;
                if (ItemName_FormatFull(text, g_FieldHud_MagFeedTabRows + self->tab * 1920 + idx * 24, 0) == 1) {
                    TextLayer_DrawControlStr(self->win, text, 15, y, 2);
                    self->ready = 1;
                }
            }
        }
    }

    y2 = 0;
    i = 0;
    iconbase = *(const FieldHudPair *)&g_FieldHud_MagMenuCoords[11];
    numBase = *(const FieldHudPair *)&g_FieldHud_MagMenuCoords[5];
    for (; i < 5; i++, y2 += 13) {
        int idx = i + self->offsets[self->tab];
        if (idx < self->counts[self->tab]) {
            char *row;
            void *mgr;
            iconpos = iconbase;
            yfx = (y2 + 252) << 12;
            iconpos.y = yfx;
            row = OV004_VOL_CPTR(g_FieldHud_MagFeedTabRows + self->tab * 1920);
            idx *= 24;
            idx = OV004_VOL_S32(idx);
            mgr = ItemInfoWin_GetInstance();
            ItemStatBox_DrawSecondaryBadge(mgr, row + idx, OV_S32_AT(row + idx, 16), &iconpos);
            key = *(FieldHudKey4 *)(g_FieldHud_MagFeedTabRows + self->tab * 1920 + idx);
            if (ItemSlot_HasQuantity(&key) == 1) {
                G9UiIcon_DrawAt(48, 0x86000, yfx, G9UiTexMgr_GetIconCtx(G8PopupFont_GetBank()));
                numpos = numBase;
                numpos.y = yfx;
                HudNumber_DrawCounter(G8TextHud_GetInstance(), &numpos, 2, 2, G8Item_GetMesetaValue(g_FieldHud_MagFeedTabRows + self->tab * 1920 + idx), -1, -1, 8, 0);
            }
        }
    }
    FieldHud_MagMenuTickArrows(self);
}
