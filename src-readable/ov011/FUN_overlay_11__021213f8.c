// FUN_overlay_11__021213f8 - readable. matched: src/ov011/FUN_overlay_11__021213f8.c
/* Construct an empty customization option row list. */
#define OV_SELF_021213F8
#include "psz_ov011.h"

void CharCreate_RowListCtor(CharCreateRowList *list)
{
    list->selected = 0;
    list->count = 0;
    list->rows = 0;
}
