// FUN_overlay_11__0211e7cc - readable. matched: src/ov011/FUN_overlay_11__0211e7cc.c
/* Deleting destructor for a soft keyboard cursor object. */
#define OV_SELF_0211E7CC
#include "psz_ov011.h"

CharCreateKbCursor *CharCreate_KbCursorDelDtor(CharCreateKbCursor *cursor)
{
    psz_delete(cursor);
    return cursor;
}
