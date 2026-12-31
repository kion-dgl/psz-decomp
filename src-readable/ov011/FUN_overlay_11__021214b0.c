// FUN_overlay_11__021214b0 - readable. matched: src/ov011/FUN_overlay_11__021214b0.c
/* Move customization row selection upward, skipping Mag color (row 5) in Dressing Room mode. */
#define OV_SELF_021214B0
#define OV011_MODEFLAGS_UPPER
#include "psz_ov011.h"

void CharCreate_RowListMoveUp(CharCreateRowList *list)
{
    --list->selected;
    if (g_CharCreate_ModeFlags[1] == 1 && list->selected == 5u)
        --list->selected;
    if (OV_S32(list->selected) < 0)
        list->selected = list->count - 1u;
}
