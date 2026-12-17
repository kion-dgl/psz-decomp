// FUN_overlay_11__0211e7b4 - readable. matched: src/ov011/FUN_overlay_11__0211e7b4.c
/* Construct a soft keyboard cursor with vtable, grid dimensions, and zeroed position. */
#define OV_SELF_0211E7B4
#include "psz_ov011.h"

void *CharCreate_KbCursorCtor(CharCreateKbCursor *cursor, int width, int height)
{
    cursor->vtable = g_CharCreate_KbCursorVtable;
    cursor->width = width;
    cursor->height = height;
    cursor->col = 0;
    cursor->row = 0;
    return cursor;
}
