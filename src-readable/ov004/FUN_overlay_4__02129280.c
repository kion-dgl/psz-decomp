// FUN_overlay_4__02129280 - readable. matched: src/ov004/FUN_overlay_4__02129280.c
/* Render the packed save timestamp (MM/DD/YYYY HH:MM) using HUD digit glyphs. */
#define OV_SELF_02129280
#include "psz_ov004.h"

void FieldHud_SaveMenuDrawTimestamp(char *self) {
    void *font;
    int handle;
    font = G8TextHud_GetInstance();
    if (font) {
        int m;
        handle = G9UiTexMgr_GetIconCtx(G8PopupFont_GetBank());
        m = OV004_VOL_TS_MONTH(self);
        QuestHud_SpawnToast(font, 0x69000, 0xf8000, 2, 2, m, 1);
        G9UiIcon_DrawAt(5, 0x77000, 0xf8000, handle);
        QuestHud_SpawnToast(font, 0x7e000, 0xf8000, 2, 2, ((FieldHudTimestamp *)(self + 36))->day, 1);
        G9UiIcon_DrawAt(5, 0x8c000, 0xf8000, handle);
        QuestHud_SpawnToast(font, 0x93000, 0xf8000, 2, 4, ((FieldHudTimestamp *)(self + 36))->year_off + 2000, 1);
        QuestHud_SpawnToast(font, 0xc1000, 0xf8000, 2, 2, ((FieldHudTimestamp *)(self + 36))->hour, 1);
        G9UiIcon_DrawAt(49, 0xd0000, 0xf8000, handle);
        QuestHud_SpawnToast(font, 0xd7000, 0xf8000, 2, 2, ((FieldHudTimestamp *)(self + 36))->minute, 1);
    }
}
