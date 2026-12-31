// FUN_overlay_4__021283a8 - readable. matched: src/ov004/FUN_overlay_4__021283a8.c
/* Update the per-category technique list, rendering levels, descriptions, and input. */
#define OV_SELF_021283A8
#include "psz_ov004.h"

void FieldHud_TechMenuUpdateList(int *menu)
{
    FieldHudTriple counts = g_FieldHud_TechCategoryCounts;
    int class_kind = 0, row_count;
    char *records;

    if (G8SaveMgr_HasLoadedProfile(EquipBag_GetInstance()))
        class_kind = OV_S8_AT(SaveMgr_GetActiveRecord(EquipBag_GetInstance()), 34);
    records = g_FieldHud_TechRowTables[class_kind];
    G9UiIcon_DrawAt(3, 0x1a000, 0xf3000, menu[9]);
    row_count = counts.v[class_kind];
    FieldHud_TechMenuDrawRowIcons(menu, 1, records, row_count, 0x1a000);
    FieldHud_TechMenuDrawCursor(menu);
    FieldHud_TechMenuDrawCategoryHeader(menu);
    FieldHud_TechMenuMoveCursor(menu, menu + 5, row_count);
    FieldHud_TechMenuDrawDetail(menu, records + menu[5] * 20);
    if (Pad_IsRepeatPressed(2)) {
        FieldHud_TechMenuSetState(menu, 1);
        StageAudio_PlayCue(0, 0, 0, 0, -1);
    }
}
