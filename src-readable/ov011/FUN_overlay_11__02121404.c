// FUN_overlay_11__02121404 - readable. matched: src/ov011/FUN_overlay_11__02121404.c
/* Destruct a customization option row list and free its spinner array. */
#define OV_SELF_02121404
#include "psz_ov011.h"

void *CharCreate_RowListDtor(CharCreateRowList *list)
{
    if (list->rows) {
        psz_delete_buf(list->rows);
        list->rows = 0;
    }
    return list;
}
