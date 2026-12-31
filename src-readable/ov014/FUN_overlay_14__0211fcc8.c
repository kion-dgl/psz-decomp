// FUN_overlay_14__0211fcc8 - readable. matched: src/ov014/FUN_overlay_14__0211fcc8.c
/* Deleting destructor for a keyboard cursor object. */
#define OV_SELF_0211FCC8
#include "psz_ov014.h"

void *MainMenu_KbCursorDeletingDtor(void *cursor)
{
    psz_delete(cursor);
    return cursor;
}
