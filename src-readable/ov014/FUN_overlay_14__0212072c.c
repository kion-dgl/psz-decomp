// FUN_overlay_14__0212072c - readable. matched: src/ov014/FUN_overlay_14__0212072c.c
/* Zero a 60-byte character summary record and reset its name slots and trailing flag bytes. */
#define OV_SELF_0212072C
#include "psz_ov014.h"

void MainMenu_CharRecClear(MainMenuCharRecord *record)
{
    AT1_MI_CpuFillFast(0, record, 60);
    TaskSlot_ClearRecord(&record->primary_name);
    TaskSlot_ClearRecord(&record->secondary_name);
    record->name_flags[0] = 0;
    record->name_flags[1] = 0;
    record->name_flags[2] = 0;
    record->name_flags[3] = 0;
}
