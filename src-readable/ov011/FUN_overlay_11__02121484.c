// FUN_overlay_11__02121484 - readable. matched: src/ov011/FUN_overlay_11__02121484.c
/* Advance customization row selection downward, skipping Mag color (row 5) in Dressing Room mode. */
#define OV_SELF_02121484
#define OV011_MODEFLAGS_LOWER
#include "psz_ov011.h"

void CharCreate_RowListMoveDown(CharCreateRowList *list)
{
    ++list->selected;
    if (g_CharCreate_ModeFlags[1] == 1 && list->selected == 5u)
        ++list->selected;
    if (OV_S32(list->selected) >= OV_S32(list->count))
        list->selected = 0;
}
